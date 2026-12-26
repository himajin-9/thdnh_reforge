#include <cmath>
#include "../gstd/StartupLog.hpp"
#include"DirectSound.hpp"
#include "../gstd/FpsController.hpp"

using namespace gstd;
using namespace directx;

/**********************************************************
//DirectSoundManager
**********************************************************/
DirectSoundManager* DirectSoundManager::thisBase_ = NULL;

DirectSoundManager::DirectSoundManager() : threadManage_(NULL)
{
	pDirectSound_ = NULL;
	pDirectSoundBuffer_ = NULL;
	CreateSoundDivision(SoundDivision::DIVISION_BGM);
	CreateSoundDivision(SoundDivision::DIVISION_SE);
	CreateSoundDivision(SoundDivision::DIVISION_VOICE);
}
DirectSoundManager::~DirectSoundManager()
{
	Logger::WriteTop(L"DirectSound：終了開始");
	if(threadManage_ != NULL)
	{
		threadManage_->Stop();
		threadManage_->Join();
		delete threadManage_;
	}
	this->Clear();
	if(pDirectSoundBuffer_ != NULL)pDirectSoundBuffer_->Release();
	if(pDirectSound_ != NULL)pDirectSound_->Release();
	panelInfo_ = NULL;
	thisBase_ = NULL;
	Logger::WriteTop(L"DirectSound：終了完了");
}
bool DirectSoundManager::Initialize(HWND hWnd)
{
	if(thisBase_ != NULL)return false;

	Logger::WriteTop(L"DirectSound：初期化");

	// Keep the manager available for scripts even on systems without an audio device.
	thisBase_ = this;
	HRESULT hrSound = DirectSoundCreate8(NULL, &pDirectSound_, NULL);
	if(FAILED(hrSound))
	{
		Logger::WriteTop(L"DirectSoundCreate8失敗");
		return false;  // DirectSound8の作成に失敗
	}

	HRESULT hrCoop = pDirectSound_->SetCooperativeLevel(hWnd,DSSCL_PRIORITY);
	if(FAILED(hrCoop))
	{
		Logger::WriteTop(L"SetCooperativeLevel失敗");
		return false;
	}

	//PrimaryBuffer初期化
	DSBUFFERDESC desc;
	ZeroMemory(&desc, sizeof(DSBUFFERDESC));
	desc.dwSize = sizeof(DSBUFFERDESC);
	desc.dwFlags = DSBCAPS_CTRLVOLUME | DSBCAPS_PRIMARYBUFFER;
	desc.dwBufferBytes = 0;
	desc.lpwfxFormat = NULL;
	HRESULT hrBuf = pDirectSound_->CreateSoundBuffer(&desc, (LPDIRECTSOUNDBUFFER*)&pDirectSoundBuffer_, NULL);
	if(FAILED(hrBuf))
	{
		Logger::WriteTop(L"CreateSoundBuffer失敗");
		return false;
	}

	WAVEFORMATEX pcmwf;
	ZeroMemory(&pcmwf, sizeof(pcmwf));
	pcmwf.wFormatTag = WAVE_FORMAT_PCM;
	pcmwf.nChannels = 2;
	pcmwf.nSamplesPerSec = 44100;
	pcmwf.nBlockAlign = 4;
	pcmwf.nAvgBytesPerSec = pcmwf.nSamplesPerSec*pcmwf.nBlockAlign;
	pcmwf.wBitsPerSample = 16;
	HRESULT hrFormat = pDirectSoundBuffer_->SetFormat(&pcmwf);
	if(FAILED(hrFormat))
	{
		Logger::WriteTop(L"SetFormat失敗");
		return false;
	}

	//管理スレッド開始
	threadManage_ = new SoundManageThread(this);
	threadManage_->Start();

	Logger::WriteTop(L"DirectSound：初期化完了");

	return true;
}
void DirectSoundManager::Clear()
{
	gstd::FpsController::TraceScope timing(gstd::FpsController::TraceScope::SoundClear);
	try
	{
		Lock lock(lock_);
		std::map<std::wstring, std::list<gstd::ref_count_ptr<SoundPlayer> > >::iterator itrNameMap;
		for(itrNameMap=mapPlayer_.begin(); itrNameMap!=mapPlayer_.end(); itrNameMap++)
		{
			std::list<gstd::ref_count_ptr<SoundPlayer> > &listPlayer = itrNameMap->second;
			std::list<gstd::ref_count_ptr<SoundPlayer> >::iterator itrPlayer;
			for(itrPlayer=listPlayer.begin(); itrPlayer!=listPlayer.end(); itrPlayer++ )
			{
				SoundPlayer* player = (*itrPlayer).GetPointer();
				if(player == NULL)continue;
				player->Stop();
			}
		}
		mapPlayer_.clear();
	}
	catch(...){}
}
gstd::ref_count_ptr<SoundPlayer> DirectSoundManager::GetPlayer(std::wstring path, bool bCreateAlways)
{
	if(threadManage_ == NULL)return NULL;
	FpsController::TraceScope timing(FpsController::TraceScope::SoundGet);
	gstd::ref_count_ptr<SoundPlayer> res;
	try
	{
		Lock lock(lock_);
		if(bCreateAlways)
		{
			res = _CreatePlayer(path);
		}
		else
		{
			res = _GetPlayer(path);
			if(res == NULL)
			{
				res = _CreatePlayer(path);
			}
		}
	}
	catch(...){}
	timing.failed = res == NULL;
	return res;
}
gstd::ref_count_ptr<SoundPlayer> DirectSoundManager::_GetPlayer(std::wstring path)
{
	// _CreatePlayer stores each player under its resolved path. Keep the
	// original order within that path and ignore pending deletions.
	auto found = mapPlayer_.find(path);
	if(found == mapPlayer_.end())return NULL;
	for(auto& entry : found->second)
	{
		SoundPlayer* player = entry.GetPointer();
		if(player != NULL && !player->bDelete_ && player->path_ == path)return entry;
	}
	return NULL;
}
gstd::ref_count_ptr<SoundPlayer> DirectSoundManager::_CreatePlayer(std::wstring path)
{
	FpsController::TraceScope createTiming(FpsController::TraceScope::SoundCreate);
	StartupLog::Operation operation("sound.open");
	gstd::ref_count_ptr<SoundPlayer> res;
	FileManager* fileManager = FileManager::GetBase();
	try
	{
		path = PathProperty::GetUnique(path);
		ref_count_ptr<FileReader> reader = fileManager->GetFileReader(path);
		if(reader == NULL)throw gstd::wexception(ErrorUtility::GetFileNotFoundErrorMessage(path).c_str());
		if(!reader->Open())throw gstd::wexception(ErrorUtility::GetFileNotFoundErrorMessage(path).c_str());

		//フォーマット確認
		int sizeFile = reader->GetFileSize();
		FileFormat format = SD_UNKNOWN;
		if(sizeFile <= 64)throw gstd::wexception();

		ByteBuffer header;
		header.SetSize(64);
		reader->ReadExact(header.GetPointer(), header.GetSize());

		if(!memcmp(header.GetPointer(), "RIFF", 4))
		{//WAVE
			format=SD_WAVE;
			WAVEFORMATEX pcmwf;
			ZeroMemory(&pcmwf, sizeof(PCMWAVEFORMAT));
			memcpy(&pcmwf, header.GetPointer(20), sizeof(WAVEFORMATEX));
			if(pcmwf.wFormatTag==85)format=SD_AWAVE;//waveヘッダmp3
			else format=SD_WAVE;
		}
		else if(!memcmp(header.GetPointer(),"OggS",4))
		{//OggVorbis
			format = SD_OGG;
		}
		else if(!memcmp(header.GetPointer(),"MThd",4))
		{//midi
			format = SD_MIDI;
		}
		else
		{//多分mp3
			format = SD_MP3;
		}

		//プレイヤ作成
		if(format==SD_WAVE)
		{//WAVE
			if(sizeFile < 1024*1024)
			{	
				//メモリ保持再生
				res = new SoundPlayerWave();
			}
			else
			{
				//ストリーミング
				res = new SoundStreamingPlayerWave();
			}
		}
		else if(format==SD_OGG)
		{//OggVorbis
			res = new SoundStreamingPlayerOgg();
		}
		else if(format==SD_MIDI)
		{//midi
		}
		else if(format==SD_MP3 || format==SD_AWAVE)
		{//mp3
			res = new SoundStreamingPlayerMp3();
		}

		bool bSuccess = true;
		bSuccess &= res != NULL;

		if(res != NULL)
		{
			//ファイルを読み込みサウンドバッファを作成
			bSuccess &= res->_CreateBuffer(reader);
			if(bSuccess)res->Seek(0);
		}
		
		if(bSuccess)
		{
			res->manager_ = this;
			res->path_ = path;
			mapPlayer_[path].push_back(res);
			std::wstring str = StringUtility::Format(L"DirectSound：音声データを読み込みました[%s]", path.c_str());
			Logger::WriteTop(str);
			return res;
		}
		else
		{
			std::wstring str = StringUtility::Format(L"DirectSound：音声データ読み込み失敗[%s]", path.c_str());
			Logger::WriteTop(str);
		}
	}
	catch(gstd::wexception &e)
	{
		std::wstring str = StringUtility::Format(L"DirectSound：音声データ読み込み失敗[%s]\n\t%s", path.c_str(), e.what());
		Logger::WriteTop(str);
	}
	return NULL;
}
gstd::ref_count_ptr<SoundDivision> DirectSoundManager::CreateSoundDivision(int index)
{
	if(mapDivision_.find(index) != mapDivision_.end())
		return mapDivision_[index];

	ref_count_ptr<SoundDivision> division = new SoundDivision();
	mapDivision_[index] = division;
	return division;
}
gstd::ref_count_ptr<SoundDivision> DirectSoundManager::GetSoundDivision(int index)
{
	if(mapDivision_.find(index) == mapDivision_.end())return NULL;
	return mapDivision_[index];
}
gstd::ref_count_ptr<SoundInfo> DirectSoundManager::GetSoundInfo(std::wstring path)
{
	std::wstring name = PathProperty::GetFileName(path);
	if(mapInfo_.find(name) == mapInfo_.end())return NULL;
	return mapInfo_[name];
}
bool DirectSoundManager::AddSoundInfoFromFile(std::wstring path)
{
	bool res = false;
	FileManager* fileManager = FileManager::GetBase();
	ref_count_ptr<FileReader> reader = fileManager->GetFileReader(path);
	if(reader == NULL || !reader->Open())
	{
		Logger::WriteTop(ErrorUtility::GetFileNotFoundErrorMessage(path));
		return false;
	}

	int sizeFile = reader->GetFileSize();
	std::vector<char> text;
	text.resize(sizeFile + 1);
	reader->Read(&text[0], sizeFile);
	text[sizeFile] = '\0'; 	

	Scanner scanner(text);
	try
	{
		while(scanner.HasNext())
		{
			Token& tok = scanner.Next();
			if(tok.GetType() == Token::TK_EOF)//Eofの識別子が来たらファイルの調査終了
			{
				break;
			}
			else if(tok.GetType() == Token::TK_ID)
			{
				std::wstring element = tok.GetElement();
				if(element == L"SoundInfo")
				{
					tok = scanner.Next();
					if(tok.GetType() == Token::TK_NEWLINE)tok = scanner.Next();
					scanner.CheckType(tok, Token::TK_OPENC);

					std::wstring name;
					ref_count_ptr<SoundInfo> info = new SoundInfo();
					while(scanner.HasNext())
					{
						tok = scanner.Next();
						if(tok.GetType() == Token::TK_CLOSEC)break;
						if(tok.GetType() !=  Token::TK_ID)continue;

						element = tok.GetElement();
						if(element == L"name")
						{
							scanner.CheckType(scanner.Next(), Token::TK_EQUAL);
							tok = scanner.Next();
							info->name_ = tok.GetString();
						}
						if(element == L"title")
						{
							scanner.CheckType(scanner.Next(), Token::TK_EQUAL);
							tok = scanner.Next();
							info->title_ = tok.GetString();
						}
						if(element == L"loop_start_time")
						{
							scanner.CheckType(scanner.Next(), Token::TK_EQUAL);
							tok = scanner.Next();
							info->timeLoopStart_ = tok.GetReal();
						}
						if(element == L"loop_end_time")
						{
							scanner.CheckType(scanner.Next(), Token::TK_EQUAL);
							tok = scanner.Next();
							info->timeLoopEnd_ = tok.GetReal();
						}
					}
					
					if(name.size() > 0)
					{
						mapInfo_[name] = info;
						std::wstring log = StringUtility::Format(L"音声情報設定:path[%s] title[%s] start[%.3f] end[%.3f]",
							name.c_str(), info->GetTitle().c_str(), info->GetLoopStartTime(), info->GetLoopEndTime());
						Logger::WriteTop(log);
					}
					
				}
			}
		}

		res = true;
	}
	catch(gstd::wexception e)
	{
		int line = scanner.GetCurrentLine();
		std::wstring log = StringUtility::Format(L"音声情報読み込み失敗:path[%s] line[%d] msg[%s]",
			path.c_str(), line, e.what());
		Logger::WriteTop(log);		
	}

	return res;
}
std::vector<gstd::ref_count_ptr<SoundInfo> > DirectSoundManager::GetSoundInfoList()
{
	std::vector<gstd::ref_count_ptr<SoundInfo> > res;
	std::map<std::wstring, ref_count_ptr<SoundInfo> >::iterator itrNameMap;
	for(itrNameMap = mapInfo_.begin(); itrNameMap != mapInfo_.end(); itrNameMap++)
	{
		gstd::ref_count_ptr<SoundInfo> info = itrNameMap->second;
		res.push_back(info);
	}
	return res;
}
void DirectSoundManager::SetFadeDeleteAll()
{
	try
	{
		Lock lock(lock_);
		std::map<std::wstring, std::list<gstd::ref_count_ptr<SoundPlayer> > >::iterator itrNameMap;
		for(itrNameMap=mapPlayer_.begin(); itrNameMap!=mapPlayer_.end(); itrNameMap++)
		{
			std::list<gstd::ref_count_ptr<SoundPlayer> > &listPlayer = itrNameMap->second;
			std::list<gstd::ref_count_ptr<SoundPlayer> >::iterator itrPlayer;
			for(itrPlayer=listPlayer.begin(); itrPlayer!=listPlayer.end(); itrPlayer++ )
			{
				SoundPlayer* player = (*itrPlayer).GetPointer();
				if(player == NULL)continue;
				player->SetFadeDelete(SoundPlayer::FADE_DEFAULT);
			}
		}
	}
	catch(...){}
}

//DirectSoundManager::SoundManageThread
DirectSoundManager::SoundManageThread::SoundManageThread(DirectSoundManager* manager)
{
	_SetOuter(manager);
	timeCurrent_ = 0;
	timePrevious_ = 0;
}
void DirectSoundManager::SoundManageThread::_Run()
{
	DirectSoundManager* manager = _GetOuter();
	while(this->GetStatus() == RUN)
	{
		timeCurrent_ = ::timeGetTime();

		{
			Lock lock(manager->GetLock());
			_Fade();
			_Arrange();
		}

		if(manager->panelInfo_ != NULL &&
			this->GetStatus() == RUN)
		{
			//クリティカルセクションの中で更新すると
			//メインスレッドとロックする可能性があります
			manager->panelInfo_->Update(manager);
		}
		timePrevious_ = timeCurrent_;
		::Sleep(100);
	}
}
void DirectSoundManager::SoundManageThread::_Arrange()
{
	DirectSoundManager* manager = _GetOuter();
	std::set<std::wstring> setRemoveKey;
	std::map<std::wstring, std::list<gstd::ref_count_ptr<SoundPlayer> > >& mapPlayer = manager->mapPlayer_;
	std::map<std::wstring, std::list<gstd::ref_count_ptr<SoundPlayer> > >::iterator itrNameMap;
	for(itrNameMap=mapPlayer.begin(); itrNameMap!=mapPlayer.end(); itrNameMap++)
	{
		std::list<gstd::ref_count_ptr<SoundPlayer> > &listPlayer = itrNameMap->second;
		std::list<gstd::ref_count_ptr<SoundPlayer> >::iterator itrPlayer;
		for(itrPlayer=listPlayer.begin(); itrPlayer!=listPlayer.end(); )
		{
			SoundPlayer* player = (*itrPlayer).GetPointer();
			bool bDelete = false;
			if(player != NULL)
			{
				bDelete |= player->bDelete_;
				bDelete |= player->bAutoDelete_ && !player->IsPlaying();
			}

			if(bDelete)
			{
				Logger::WriteTop(StringUtility::Format(L"DirectSound：音声データ解放[%s]", player->GetPath().c_str()));
				player->Stop();
				itrPlayer = listPlayer.erase(itrPlayer);
			}
			else
				itrPlayer++;
		}

		if(listPlayer.size() == 0)
			setRemoveKey.insert(itrNameMap->first);
	}

	std::set<std::wstring>::iterator itrRemove;
	for(itrRemove = setRemoveKey.begin(); itrRemove != setRemoveKey.end(); itrRemove++)
	{
		std::wstring key = *itrRemove;
		mapPlayer.erase(key);
	}
}
void DirectSoundManager::SoundManageThread::_Fade()
{
	DirectSoundManager* manager = _GetOuter();
	int timeGap = timeCurrent_ - timePrevious_;
	std::map<std::wstring, std::list<gstd::ref_count_ptr<SoundPlayer> > >& mapPlayer = manager->mapPlayer_;

	std::map<std::wstring, std::list<gstd::ref_count_ptr<SoundPlayer> > >::iterator itrNameMap;
	for(itrNameMap=mapPlayer.begin(); itrNameMap!=mapPlayer.end(); itrNameMap++)
	{
		std::list<gstd::ref_count_ptr<SoundPlayer> > &listPlayer = itrNameMap->second;
		std::list<gstd::ref_count_ptr<SoundPlayer> >::iterator itrPlayer;
		for(itrPlayer=listPlayer.begin(); itrPlayer!=listPlayer.end(); itrPlayer++ )
		{
			SoundPlayer* player = (*itrPlayer).GetPointer();
			if(player == NULL)continue;
			double rateFade = player->GetFadeVolumeRate();
			if(rateFade == 0)continue;

			double rateVolume = player->GetVolumeRate();
			rateFade *= (double)timeGap / (double)1000.0;
			rateVolume += rateFade;
			player->SetVolumeRate(rateVolume);

			if(rateVolume <= 0 && player->bFadeDelete_)
			{
				player->Stop();
				player->Delete();
			}
		}
	}
}


/**********************************************************
//SoundInfoPanel
**********************************************************/
SoundInfoPanel::SoundInfoPanel()
{
	timeLastUpdate_=0;
	timeUpdateInterval_ = 500;
}
bool SoundInfoPanel::_AddedLogger(HWND hTab)
{
	Create(hTab);

	gstd::WListView::Style styleListView;
	styleListView.SetStyle(WS_CHILD | WS_VISIBLE | 
		LVS_REPORT | LVS_SHOWSELALWAYS | LVS_SINGLESEL| LVS_NOSORTHEADER);
	styleListView.SetStyleEx(WS_EX_CLIENTEDGE);
	styleListView.SetListViewStyleEx(LVS_EX_FULLROWSELECT|LVS_EX_GRIDLINES);
	wndListView_.Create(hWnd_, styleListView);

	wndListView_.AddColumn(64, ROW_ADDRESS, L"Address");
	wndListView_.AddColumn(96, ROW_FILENAME, L"Name");
	wndListView_.AddColumn(48, ROW_FULLPATH, L"Path");
	wndListView_.AddColumn(32, ROW_COUNT_REFFRENCE, L"Ref");

	return true;
}
void SoundInfoPanel::LocateParts()
{
	int wx = GetClientX();
	int wy = GetClientY();
	int wWidth = GetClientWidth();
	int wHeight = GetClientHeight();

	wndListView_.SetBounds(wx, wy, wWidth, wHeight);
}
void SoundInfoPanel::Update(DirectSoundManager* soundManager)
{
	if(!IsWindowVisible())return;
	int time = timeGetTime();
	if(abs(time - timeLastUpdate_) < timeUpdateInterval_)return;
	timeLastUpdate_ = time;

	//クリティカルセクション内で、ウィンドウにメッセージを送ると
	//ロックする可能性があるので、表示する情報のみをコピーする
	std::list<Info> listInfo;
	{
		Lock lock(soundManager->GetLock());
		std::map<std::wstring, std::list<gstd::ref_count_ptr<SoundPlayer> > >& mapPlayer = soundManager->mapPlayer_;
		std::map<std::wstring, std::list<gstd::ref_count_ptr<SoundPlayer> > >::iterator itrNameMap;
		for(itrNameMap=mapPlayer.begin(); itrNameMap!=mapPlayer.end(); itrNameMap++)
		{
			std::wstring path = itrNameMap->first;
			std::list<gstd::ref_count_ptr<SoundPlayer> > &listPlayer = itrNameMap->second;
			std::list<gstd::ref_count_ptr<SoundPlayer> >::iterator itrPlayer;
			for(itrPlayer=listPlayer.begin(); itrPlayer!=listPlayer.end(); itrPlayer++ )
			{
				SoundPlayer* player = (*itrPlayer).GetPointer();
				if(player == NULL)continue;

				void* address = player;
				Info info;
				info.address = address;
				info.path = path;
				info.countRef = (*itrPlayer).GetReferenceCount();
				listInfo.push_back(info);
			}
		}
	}

	std::set<std::wstring> setKey;
	std::list<Info>::iterator itrInfo;
	for(itrInfo = listInfo.begin(); itrInfo != listInfo.end(); itrInfo++)
	{
		Info& info = *itrInfo;
		void* address = info.address;
		std::wstring path = info.path;
		int countRef = info.countRef;
		std::wstring key = StringUtility::Format(L"%p", address);
		int index = wndListView_.GetIndexInColumn(key, ROW_ADDRESS);
		if(index == -1)
		{
			index = wndListView_.GetRowCount();
			wndListView_.SetText(index, ROW_ADDRESS, key);
		}

		wndListView_.SetText(index, ROW_FILENAME, PathProperty::GetFileName(path));
		wndListView_.SetText(index, ROW_FULLPATH, path);
		wndListView_.SetText(index, ROW_COUNT_REFFRENCE, StringUtility::Format(L"%d", countRef));

		setKey.insert(key);		
	}

	for(int iRow=0; iRow<wndListView_.GetRowCount();)
	{
		std::wstring key = wndListView_.GetText(iRow, ROW_ADDRESS);
		if(setKey.find(key) != setKey.end())iRow++;
		else wndListView_.DeleteRow(iRow);
	}
}
/**********************************************************
//SoundDivision
**********************************************************/
SoundDivision::SoundDivision()
{
	rateVolume_ = 100;
}
void SoundDivision::SetVolumeRate(double rate)
{
	if(!std::isfinite(rate))return;
	rateVolume_ = rate < 0 ? 0 : (rate > 100 ? 100 : rate);
}
SoundDivision::~SoundDivision()
{

}

/**********************************************************
//SoundPlayer
**********************************************************/
SoundPlayer::SoundPlayer()
{
	manager_ = NULL;
	pDirectSoundBuffer_ = NULL;
	reader_ = NULL;

	ZeroMemory(&formatWave_, sizeof(WAVEFORMATEX));
	bLoop_  = false;
	timeLoopStart_ = 0;
	timeLoopEnd_ = 0;

	bDelete_ = false;
	bFadeDelete_ = false;
	bAutoDelete_ = false;
	rateVolume_ = 100.0;
	rateVolumeFadePerSec_ = 0;
	bPause_ = false;
}
SoundPlayer::~SoundPlayer()
{
	StartupLog::Operation operation("sound.release");
	Stop();
	if(pDirectSoundBuffer_ != NULL)pDirectSoundBuffer_->Release();
}
void SoundPlayer::_SetSoundInfo()
{
	gstd::ref_count_ptr<SoundInfo> info = manager_->GetSoundInfo(path_);
	if(info == NULL)return;
	timeLoopStart_ = info->GetLoopStartTime();
	timeLoopEnd_ = info->GetLoopEndTime();
}
void SoundPlayer::SetSoundDivision(gstd::ref_count_ptr<SoundDivision> div)
{
	division_ = div;
}
void SoundPlayer::SetSoundDivision(int index)
{
	{
		Lock lock(lock_);
		DirectSoundManager* manager = DirectSoundManager::GetBase();
		gstd::ref_count_ptr<SoundDivision> div = manager->GetSoundDivision(index);
		if(div != NULL)SetSoundDivision(div);
	}
}
bool SoundPlayer::Play()
{
	PlayStyle style;
	return Play(style);
}
bool SoundPlayer::Play(PlayStyle& style)
{
	return false;
}
bool SoundPlayer::Stop()
{
	return false;
}
bool SoundPlayer::IsPlaying()
{
	return false;
}
double SoundPlayer::GetVolumeRate()
{
	double res = 0;
	{
		Lock lock(lock_);
		res = rateVolume_;
	}
	return res;
}
bool SoundPlayer::SetVolumeRate(double rateVolume)
{
	if(!std::isfinite(rateVolume))return false;
	{
		Lock lock(lock_);
		if(rateVolume < 0)rateVolume = 0.0;
		if(rateVolume > 100)rateVolume = 100.0;
		rateVolume_ = rateVolume;

		double rateDiv = 100.0;
		if(division_ != NULL)
			rateDiv = division_->GetVolumeRate();
		double rate = rateVolume_ / 100.0 * rateDiv / 100.0;

		//int volume = (int)((double)(DirectSoundManager::SD_VOLUME_MAX - DirectSoundManager::SD_VOLUME_MIN) * rate);
		//pDirectSoundBuffer_->SetVolume(DirectSoundManager::SD_VOLUME_MIN+volume);
		int volume = _GetValumeAsDirectSoundDecibel(rate);
		pDirectSoundBuffer_->SetVolume(volume);
	}

	return true;
}
bool SoundPlayer::SetPanRate(double ratePan)
{
	if(!std::isfinite(ratePan))return false;
	{
		Lock lock(lock_);
		if(ratePan < -100)ratePan = -100.0;
		if(ratePan > 100)ratePan = 100.0;

		double rateDiv = 100.0;
		if(division_ != NULL)
			rateDiv = division_->GetVolumeRate();
		double rate = rateVolume_ / 100.0 * rateDiv / 100.0;
		int volume = (int)((double)(DirectSoundManager::SD_VOLUME_MAX - DirectSoundManager::SD_VOLUME_MIN) * rate);
		//int volume = _GetValumeAsDirectSoundDecibel(rate);

		double span = (DSBPAN_RIGHT - DSBPAN_LEFT) / 2;
		span = volume / 2;
		double pan = span * ratePan / 100;
		HRESULT hr = pDirectSoundBuffer_->SetPan((int)pan);
	}

	return true;
}
double SoundPlayer::GetFadeVolumeRate()
{
	double res = 0;
	{
		Lock lock(lock_);
		res = rateVolumeFadePerSec_;
	}
	return res;
}
void SoundPlayer::SetFade(double rateVolumeFadePerSec)
{
	if(!std::isfinite(rateVolumeFadePerSec))return;
	{
		Lock lock(lock_);
		rateVolumeFadePerSec_ = rateVolumeFadePerSec;
	}
}
void SoundPlayer::SetFadeDelete(double rateVolumeFadePerSec)
{
	{
		Lock lock(lock_);
		bFadeDelete_ = true;
		SetFade(rateVolumeFadePerSec);
	}
}
int SoundPlayer::_GetValumeAsDirectSoundDecibel(float rate)
{
	int result = 0;
	if(!std::isfinite(rate))return DSBVOLUME_MIN;
	if(rate >= 1.0f)
	{
		result = DSBVOLUME_MAX;
	}
	else if(rate <= 0.0f)
	{
		result = DSBVOLUME_MIN;
	}
	else
	{
		// 10dBで音量2倍。
		// →(求めるdB)
		//	 = 10 * log2(音量)
		//	 = 10 * ( log10(音量) / log10(2) )
		//	 = 33.2... * log10(音量)
		result = (int)(33.2f * log10(rate) * 100);
		if(result < DSBVOLUME_MIN)result = DSBVOLUME_MIN;
	}
	return result;
}

//PlayStyle
SoundPlayer::PlayStyle::PlayStyle()
{
	bLoop_ = false;
	timeLoopStart_ = 0;
	timeLoopEnd_ = 0;
	timeStart_ = 0;
	bRestart_ = false;
}
bool SoundPlayer::PlayStyle::SetLoopRange(double start, double end, DWORD unitsPerSecond)
{
	if(!unitsPerSecond || !std::isfinite(start) || !std::isfinite(end))return false;
	timeLoopStart_ = start / unitsPerSecond;
	timeLoopEnd_ = end / unitsPerSecond;
	return true;
}

SoundPlayer::PlayStyle::~PlayStyle()
{

}

/**********************************************************
//SoundStreamingPlayer
**********************************************************/
SoundStreamingPlayer::SoundStreamingPlayer()
{
	sizeCopy_ = 0;
	pDirectSoundNotify_ = NULL;
	ZeroMemory(hEvent_, sizeof(HANDLE) * 3);
	thread_ = new StreamingThread(this);
	bStreaming_ = true;
	bRequestStop_ = false;
}
SoundStreamingPlayer::~SoundStreamingPlayer()
{
	this->Stop();
	thread_->Join();
	for(int iEvent=0; iEvent<3;iEvent++)
	{
		if(hEvent_[iEvent])::CloseHandle(hEvent_[iEvent]);
	}
	if(pDirectSoundNotify_ != NULL)pDirectSoundNotify_->Release();
	delete thread_;
}
bool SoundStreamingPlayer::_CreateSoundEvent(WAVEFORMATEX& formatWave)
{
	sizeCopy_ = formatWave.nAvgBytesPerSec;
	HRESULT hrNotify = pDirectSoundBuffer_->QueryInterface(IID_IDirectSoundNotify,(LPVOID*)&pDirectSoundNotify_);
	if(FAILED(hrNotify) || !pDirectSoundNotify_)return false;
	DSBPOSITIONNOTIFY pn[3];
	for(int iEvent=0; iEvent<3; iEvent++)
	{
		hEvent_[iEvent] = CreateEvent(NULL,FALSE,FALSE,NULL);
		if(!hEvent_[iEvent])return false;
		pn[iEvent].hEventNotify = hEvent_[iEvent];
	}

	pn[0].dwOffset = 0;
	pn[1].dwOffset = formatWave.nAvgBytesPerSec;
	pn[2].dwOffset = DSBPN_OFFSETSTOP;
	return SUCCEEDED(pDirectSoundNotify_->SetNotificationPositions(3, pn));
}
void SoundStreamingPlayer::_CopyBuffer(LPVOID pMem, DWORD dwSize)
{
	char* out = static_cast<char*>(pMem);
	DWORD written = 0;
	bool rewound = false;
	while(written < dwSize && dwSize <= INT_MAX)
	{
		const int count = static_cast<int>(dwSize - written);
		const PcmRead result = _ReadPcm(out + written, count);
		if(result.bytes < 0 || result.bytes > count)break;
		written += result.bytes;
		if(result.failed)break;
		if(result.bytes == 0){
			// Never spin under the playback lock if a loop yields no PCM.
			if(!bLoop_ || rewound || !Seek(timeLoopStart_))break;
			rewound = true;
		}
		else rewound = false;
	}
	if(written < dwSize){
		memset(out + written, _Silence(), dwSize - written);
		_RequestStop();
	}
}

void SoundStreamingPlayer::_CopyStream(int indexCopy)
{
	{
		Lock lock(lock_);
		LPVOID pMem1,pMem2;
		DWORD dwSize1,dwSize2;

		HRESULT hr = pDirectSoundBuffer_->Lock(sizeCopy_*indexCopy, sizeCopy_, &pMem1, &dwSize1, &pMem2, &dwSize2, 0);
		if(hr==DSERR_BUFFERLOST)
		{
			hr=pDirectSoundBuffer_->Restore();
			hr=pDirectSoundBuffer_->Lock(sizeCopy_*indexCopy, sizeCopy_, &pMem1, &dwSize1, &pMem2, &dwSize2, 0);
		}
		if(FAILED(hr)){_RequestStop();Stop();return;}

		if(bRequestStop_)
		{
			Stop();	
		}

		if(!bStreaming_ || (IsPlaying() && !bRequestStop_))
		{
			if(dwSize1 > 0)_CopyBuffer(pMem1, dwSize1);//バッファ前半
			if(dwSize2 > 0)_CopyBuffer(pMem2, dwSize2);//バッファ後半
		}
		else
		{
			//演奏中でなければ無音を書き込む
			memset(pMem1, _Silence(), dwSize1);
			if(dwSize2 != 0)
				memset(pMem2, _Silence(), dwSize2);
		}
		if(FAILED(pDirectSoundBuffer_->Unlock(pMem1, dwSize1, pMem2, dwSize2)))_RequestStop();
	}
}
bool SoundStreamingPlayer::Play(PlayStyle& style)
{
	Lock play(playLock_);
	if(IsPlaying())return true;
	// A previous decoder may still be completing a copy under lock_.
	if(thread_->Join() != WAIT_OBJECT_0 || !pDirectSoundBuffer_)return false;
	{
		Lock lock(lock_);
		if(bFadeDelete_)
			SetVolumeRate(100);
		bFadeDelete_ = false;

		SetFade(0);

		bLoop_ = style.IsLoopEnable();
		timeLoopStart_ = style.GetLoopStartTime();
		timeLoopEnd_ = style.GetLoopEndTime();
//		if(timeLoopEnd_ == 0)timeLoopEnd_ = (double)sizeWave_ / (double)formatWave_.nAvgBytesPerSec;
//		fadeValuePerMillSec_ = 0;

		_SetSoundInfo();

		bRequestStop_ = false;
		if(!(bPause_ && style.IsRestart()))
		{
			if(!this->Seek(style.GetStartTime()))return false;
			pDirectSoundBuffer_->SetCurrentPosition(0);
		}

		if(bStreaming_) 
		{
			for(auto signal : hEvent_)ResetEvent(signal);
			thread_->Start();
			if(FAILED(pDirectSoundBuffer_->Play(0, 0, DSBPLAY_LOOPING))){
				Stop();
				return false;
			}
		}
		else
		{
			DWORD dwFlags = 0;
			if(style.IsLoopEnable())
				dwFlags = DSBPLAY_LOOPING;
			pDirectSoundBuffer_->Play(0, 0, dwFlags);
		}
		bPause_ = false;
	}
	return true;
}
bool SoundStreamingPlayer::Stop()
{
	{
		Lock lock(lock_);
		if(IsPlaying())
			bPause_ = true;

		if(pDirectSoundBuffer_ != NULL)
			pDirectSoundBuffer_->Stop();

		thread_->Stop();
		if(hEvent_[2])SetEvent(hEvent_[2]);
	}
	return true;
}
bool SoundStreamingPlayer::IsPlaying()
{
	return thread_->GetStatus() == Thread::RUN;
}
//StreamingThread
void SoundStreamingPlayer::StreamingThread::_Run()
{
	SoundStreamingPlayer* player = _GetOuter();

	DWORD point = 0;
	player->pDirectSoundBuffer_->GetCurrentPosition(&point, 0);
	if(point == 0)
		player->_CopyStream(0);

	while(this->GetStatus() == RUN)
	{
		DWORD num = WaitForMultipleObjects(3, player->hEvent_, FALSE, INFINITE);
		if(GetStatus() != RUN)break;
		if(num == WAIT_FAILED)throw wexception(L"Audio wait failed");
		if(num==WAIT_OBJECT_0)
			player->_CopyStream(1);
		else if(num==WAIT_OBJECT_0+1)
			player->_CopyStream(0);
		else if(num==WAIT_OBJECT_0+2)
			break;
	}
}

/**********************************************************
//SoundPlayerWave
**********************************************************/
SoundPlayerWave::SoundPlayerWave()
{

}
SoundPlayerWave::~SoundPlayerWave()
{
}
// Skip RIFF chunks by their declared length, including word alignment.
// Both in-memory and streaming PCM readers start at the first data byte.
static int ReadWaveHeader(FileReader& reader, WAVEFORMATEX& format)
{
	char id[4];
	reader.ReadExact(id, 4);
	if(memcmp(id, "RIFF", 4))throw false;
	int riff = reader.ReadInteger();
	if(riff < 4 || riff > reader.Remaining())throw false;
	int end = reader.GetFilePointer() + riff;
	reader.ReadExact(id, 4);
	if(memcmp(id, "WAVE", 4))throw false;
	bool haveFormat = false;
	while(end - reader.GetFilePointer() >= 8)
	{
		reader.ReadExact(id, 4);
		int length = reader.ReadInteger();
		int start = reader.GetFilePointer();
		if(length < 0 || length > end - start)throw false;
		if(!memcmp(id, "data", 4)){
			if(!haveFormat || !length || length % format.nBlockAlign)throw false;
			return length;
		}
		if(!memcmp(id, "fmt ", 4)){
			if(length < 16)throw false;
			format = WAVEFORMATEX();
			reader.ReadExact(&format, 16);
			if(!format.nBlockAlign || !format.nSamplesPerSec || !format.nAvgBytesPerSec ||
				format.nAvgBytesPerSec > DSBSIZE_MAX / 2)throw false;
			if(format.wFormatTag == WAVE_FORMAT_PCM){
				const DWORD bytes = (DWORD)format.nChannels * ((format.wBitsPerSample + 7) / 8);
				if(!bytes || bytes != format.nBlockAlign ||
					(ULONGLONG)bytes * format.nSamplesPerSec != format.nAvgBytesPerSec)throw false;
			}
			haveFormat = true;
		}
		int next = start + length;
		if(next >= end || !reader.Seek(next + (length & 1)))throw false;
	}
	throw false;
}

bool SoundPlayerWave::_CreateBuffer(gstd::ref_count_ptr<gstd::FileReader> reader)
{
	StartupLog::Operation operation("wav.load");
	FileManager* fileManager = FileManager::GetBase();
	DirectSoundManager* soundManager = DirectSoundManager::GetBase();

	reader_ = reader;
	reader_->SetFilePointerBegin();

	try
	{
		int sizeWave = ReadWaveHeader(*reader_, formatWave_);

		int posWaveStart = reader_->GetFilePointer();

		//Bufferの作製
		DSBUFFERDESC desc;
		ZeroMemory(&desc,sizeof(DSBUFFERDESC));
		desc.dwSize = sizeof(DSBUFFERDESC);
		desc.dwFlags = DSBCAPS_CTRLVOLUME | DSBCAPS_CTRLPAN | DSBCAPS_GETCURRENTPOSITION2 | DSBCAPS_GLOBALFOCUS | DSBCAPS_LOCDEFER;
		desc.dwBufferBytes = sizeWave;
		desc.lpwfxFormat = &formatWave_;
		HRESULT hrBuffer = soundManager->GetDirectSound()->CreateSoundBuffer(&desc, (LPDIRECTSOUNDBUFFER*)&pDirectSoundBuffer_, NULL);
		if(FAILED(hrBuffer))throw(false);

		//Bufferへ書き込む
		LPVOID pMem1,pMem2;
		DWORD dwSize1,dwSize2;
		HRESULT hrLock= pDirectSoundBuffer_->Lock(0, sizeWave, &pMem1, &dwSize1, &pMem2, &dwSize2, 0);
		if(hrLock==DSERR_BUFFERLOST)
		{
			hrLock = pDirectSoundBuffer_->Restore();
			hrLock = pDirectSoundBuffer_->Lock(0, sizeWave, &pMem1, &dwSize1, &pMem2, &dwSize2, 0);
		}
		if(FAILED(hrLock))throw(false);

		bool complete = reader_->Seek(posWaveStart) &&
			reader_->Read(pMem1, dwSize1) == dwSize1 &&
			(!dwSize2 || reader_->Read(pMem2, dwSize2) == dwSize2);
		hrLock = pDirectSoundBuffer_->Unlock(pMem1, dwSize1, pMem2, dwSize2);
		if(!complete || FAILED(hrLock))return false;
		pcmBytes_ = sizeWave;
		// The DirectSound buffer owns the PCM now. Release the file or archive entry.
		reader_ = NULL;
	}
	catch(...)
	{
		return false;
	}

	return true;
}
bool SoundPlayerWave::Play(PlayStyle& style)
{
	StartupLog::Operation operation("wav.play");
	{	
		Lock lock(lock_);
		if(bFadeDelete_)
			SetVolumeRate(100);
		bFadeDelete_ = false;

		SetFade(0);

		DWORD dwFlags = 0;
		if(style.IsLoopEnable())
			dwFlags = DSBPLAY_LOOPING;

		if(!(bPause_ && style.IsRestart()))
		{
			if(!this->Seek(style.GetStartTime()))return false;
		}

		HRESULT hr = pDirectSoundBuffer_->Play(0, 0, dwFlags);
		if(hr==DSERR_BUFFERLOST)
		{
			this->Restore();
		}

		bPause_ = false;
	}
	return true;
}
bool SoundPlayerWave::Stop()
{
	{
		Lock lock(lock_);
		if(IsPlaying())
			bPause_ = true;

		if(pDirectSoundBuffer_ != NULL)
			pDirectSoundBuffer_->Stop();
	}
	return true;
}
bool SoundPlayerWave::IsPlaying()
{
	if(!pDirectSoundBuffer_)return false;
	DWORD status = 0;
	pDirectSoundBuffer_->GetStatus(&status);
	bool res = (status & DSBSTATUS_PLAYING) > 0;
	return res;
}
bool SoundPlayerWave::Seek(double time)
{
	Lock lock(lock_);
	const double offset = time * formatWave_.nAvgBytesPerSec;
	if(!pDirectSoundBuffer_ || !(offset >= 0 && offset < pcmBytes_))return false;
	return SUCCEEDED(pDirectSoundBuffer_->SetCurrentPosition(static_cast<DWORD>(offset)));
}
/**********************************************************
//SoundStreamingPlayerWave
**********************************************************/
SoundStreamingPlayerWave::SoundStreamingPlayerWave()
{
	posWaveStart_ = 0;
	posWaveEnd_ = 0;
}
SoundStreamingPlayerWave::~SoundStreamingPlayerWave()
{
	Stop();
	thread_->Join();
}
bool SoundStreamingPlayerWave::_CreateBuffer(gstd::ref_count_ptr<gstd::FileReader> reader)
{
	StartupLog::Operation operation("wav.stream.load");
	FileManager* fileManager = FileManager::GetBase();
	DirectSoundManager* soundManager = DirectSoundManager::GetBase();

	reader_ = reader;
	reader_->SetFilePointerBegin();

	try
	{
		int sizeWave = ReadWaveHeader(*reader_, formatWave_);

		posWaveStart_ = reader_->GetFilePointer();
		posWaveEnd_ = posWaveStart_ + sizeWave;
		reader_->Seek(posWaveStart_);
	}
	catch(...)
	{
		return false;
	}

	//Bufferの作製
	DSBUFFERDESC desc;
	ZeroMemory(&desc, sizeof(DSBUFFERDESC));
	desc.dwSize=sizeof(DSBUFFERDESC);
	desc.dwFlags=DSBCAPS_CTRLVOLUME | DSBCAPS_CTRLPAN | DSBCAPS_GETCURRENTPOSITION2 | DSBCAPS_GLOBALFOCUS  | DSBCAPS_CTRLPOSITIONNOTIFY|DSBCAPS_LOCSOFTWARE ;
	desc.dwBufferBytes=2*formatWave_.nAvgBytesPerSec;
	desc.lpwfxFormat=&formatWave_;
	HRESULT hrBuffer = soundManager->GetDirectSound()->CreateSoundBuffer(&desc,(LPDIRECTSOUNDBUFFER*)&pDirectSoundBuffer_,NULL);
	if(FAILED(hrBuffer))return false;

	//イベント作成
	return _CreateSoundEvent(formatWave_);
}
// 15 / 44100.0 * 44100 can be just below 15. Restore an integer frame
// only if converting it back produces exactly the supplied time.
static double PcmFrame(double time, DWORD rate)
{
	const double frame = std::floor(time * rate);
	const double next = frame + 1;
	return next / rate == time ? next : frame;
}

static double WaveOffset(double time, const WAVEFORMATEX& format)
{
	if(format.wFormatTag == WAVE_FORMAT_PCM)
		return PcmFrame(time, format.nSamplesPerSec) * format.nBlockAlign;
	return time * format.nAvgBytesPerSec;
}

SoundStreamingPlayer::PcmRead SoundStreamingPlayerWave::_ReadPcm(char* out, int count)
{
	StartupLog::Operation operation("wav.stream.copy");
	const int block = formatWave_.nBlockAlign;
	int end = posWaveEnd_;
	const double limit = WaveOffset(timeLoopEnd_, formatWave_);
	if(timeLoopEnd_ > 0 && limit < end - posWaveStart_)
		end = posWaveStart_ + int(limit) / block * block;

	const int pos = reader_->GetFilePointer();
	if(pos < posWaveStart_)return {0, true};
	if(pos >= end)return {0, false};
	count = (std::min)(count, end - pos);
	const DWORD n = reader_->Read(out, count);
	return {static_cast<int>(n), n != static_cast<DWORD>(count)};
}
bool SoundStreamingPlayerWave::Seek(double time)
{
	Lock lock(lock_);
	const int block = formatWave_.nBlockAlign;
	double offset = WaveOffset(time, formatWave_);
	if(!(offset >= 0 && offset < posWaveEnd_ - posWaveStart_))return false;
	return reader_->Seek(posWaveStart_ + int(offset) / block * block) != FALSE;
}
/**********************************************************
//SoundStreamingPlayerOgg
**********************************************************/
SoundStreamingPlayerOgg::SoundStreamingPlayerOgg() : fileOgg_()
{
}
SoundStreamingPlayerOgg::~SoundStreamingPlayerOgg()
{
	this->Stop();
	thread_->Join();
	ov_clear(&fileOgg_);
}
bool SoundStreamingPlayerOgg::_CreateBuffer(gstd::ref_count_ptr<gstd::FileReader> reader)
{
	FileManager* fileManager = FileManager::GetBase();
	DirectSoundManager* soundManager = DirectSoundManager::GetBase();

	reader_ = reader;
	reader_->SetFilePointerBegin();

	//oggVorbis使用準備
	oggCallBacks_.read_func  = SoundStreamingPlayerOgg::_ReadOgg;
	oggCallBacks_.seek_func  = SoundStreamingPlayerOgg::_SeekOgg;
	oggCallBacks_.close_func = SoundStreamingPlayerOgg::_CloseOgg;
	oggCallBacks_.tell_func  = SoundStreamingPlayerOgg::_TellOgg;
	if(ov_open_callbacks(this, &fileOgg_, NULL, 0, oggCallBacks_) != 0)return false;
	vorbis_info* vi = ov_info( &fileOgg_, -1 );
	if(vi == NULL)return false;

	//WAVEHEADERの大きさを取得
	//ただしsizeof演算子だと正確な大きさが測れません。
	WAVEFILEHEADER wfh;
	LONG sizeWaveHeader = sizeof(wfh.cRIFF) + sizeof(wfh.iSizeRIFF) + sizeof(wfh.cType) +
							sizeof(wfh.cFmt)  + sizeof(wfh.iSizeFmt)  + sizeof(wfh.WaveFmt) +
							sizeof(wfh.cData) + sizeof(wfh.iSizeData);
	const ogg_int64_t samples = ov_pcm_total(&fileOgg_, -1);
	if(vi->channels <= 0 || vi->rate <= 0 || vi->rate > DSBSIZE_MAX / (4 * vi->channels) ||
		samples <= 0 || samples > (LONG_MAX - sizeWaveHeader) / (2 * vi->channels))return false;
	LONG sizeData = (LONG)(samples * vi->channels * 2);

	//WAVEHEADERの中身を定義
	memcpy(wfh.cRIFF, "RIFF", 4 );
	wfh.iSizeRIFF = sizeWaveHeader + sizeData - 8;
	memcpy(wfh.cType, "WAVE", 4 );
	memcpy(wfh.cFmt, "fmt ", 4 );
	wfh.iSizeFmt = sizeof(WAVEFORMATEX);
	wfh.WaveFmt.cbSize          = sizeof(WAVEFORMATEX);
	wfh.WaveFmt.wFormatTag      = WAVE_FORMAT_PCM;
	wfh.WaveFmt.nChannels       = vi->channels;
	wfh.WaveFmt.nSamplesPerSec  = vi->rate;
	wfh.WaveFmt.nAvgBytesPerSec = vi->rate * vi->channels * 2;
	wfh.WaveFmt.nBlockAlign     = vi->channels * 2;
	wfh.WaveFmt.wBitsPerSample  = 2 * 8;
	memcpy( wfh.cData, "data", 4 );
	wfh.iSizeData = sizeData;

	this->formatWave_ = wfh.WaveFmt;

	//Bufferの作製
	DWORD sizeBuffer = (std::min<DWORD>)(2 * formatWave_.nAvgBytesPerSec, sizeData);

	DSBUFFERDESC desc;
	ZeroMemory(&desc, sizeof(DSBUFFERDESC));
	desc.dwSize = sizeof(DSBUFFERDESC);
	desc.dwFlags = DSBCAPS_CTRLVOLUME | DSBCAPS_CTRLPAN | DSBCAPS_GETCURRENTPOSITION2 | DSBCAPS_GLOBALFOCUS  | DSBCAPS_CTRLPOSITIONNOTIFY|DSBCAPS_LOCSOFTWARE ;
	desc.dwBufferBytes = sizeBuffer;
	desc.lpwfxFormat = &formatWave_;
	HRESULT hrBuffer = soundManager->GetDirectSound()->CreateSoundBuffer(&desc,(LPDIRECTSOUNDBUFFER*)&pDirectSoundBuffer_,NULL);
	if(FAILED(hrBuffer))return false;

	//イベント作成
	bStreaming_ = sizeBuffer != sizeData;
	if(bStreaming_ && !_CreateSoundEvent(formatWave_))return false;
	if(!bStreaming_)
	{
		sizeCopy_ = sizeData;
		_CopyStream(0);
		if(bRequestStop_)return false;
	}

	return true;
}
SoundStreamingPlayer::PcmRead SoundStreamingPlayerOgg::_ReadPcm(char* out, int count)
{
	if(timeLoopEnd_ > 0){
		double remaining;
		if(ov_streams(&fileOgg_) == 1){
			const ogg_int64_t pos = ov_pcm_tell(&fileOgg_);
			if(pos < 0)return {0, true};
			remaining = (PcmFrame(timeLoopEnd_, formatWave_.nSamplesPerSec) - pos) * formatWave_.nBlockAlign;
		}else{
			// Chained streams can have different sample rates.
			const double now = ov_time_tell(&fileOgg_);
			if(now < 0)return {0, true};
			remaining = (timeLoopEnd_ - now) * formatWave_.nAvgBytesPerSec;
		}
		if(remaining < count){
			count = remaining > 0 ? (int)remaining : 0;
			count -= count % formatWave_.nBlockAlign;
		}
	}
	const int n = count ? ov_read(&fileOgg_, out, count, 0, 2, 1, NULL) : 0;
	return {n, n < 0};
}
bool SoundStreamingPlayerOgg::Seek(double time)
{
	Lock lock(lock_);
	if(!std::isfinite(time) || time < 0)return false;
	if(ov_streams(&fileOgg_) == 1){
		const double frame = PcmFrame(time, formatWave_.nSamplesPerSec);
		if(frame >= ov_pcm_total(&fileOgg_, -1))return false;
		return ov_pcm_seek(&fileOgg_, static_cast<ogg_int64_t>(frame)) == 0;
	}
	return ov_time_seek(&fileOgg_, time) == 0;
}

size_t SoundStreamingPlayerOgg::_ReadOgg(void* ptr, size_t size, size_t nmemb, void* source)
{
	SoundStreamingPlayerOgg* player = (SoundStreamingPlayerOgg*)source;

	if(size == 0 || nmemb > MAXDWORD / size)return 0;
	const DWORD bytes = static_cast<DWORD>(size * nmemb);
	return player->reader_->Read(ptr, bytes) / size;
}
int SoundStreamingPlayerOgg::_SeekOgg( void* source, ogg_int64_t offset, int whence)
{
	//現在の位置情報などをセットするコールバック関数です。
	SoundStreamingPlayerOgg* player = (SoundStreamingPlayerOgg*)source;
	// FileReader uses signed 32-bit positions even on Win64.
	const ogg_int64_t length = player->reader_->GetFileSize();
	ogg_int64_t base = 0;
	switch(whence)
	{
		case SEEK_SET: break;
		case SEEK_CUR: base = player->reader_->GetFilePointer(); break;
		case SEEK_END: base = length; break;
		default: return -1;
	}
	if(base < 0 || length < 0 || offset < -base || offset > length - base)return -1;
	return player->reader_->Seek(static_cast<LONG>(base + offset)) ? 0 : -1;
}
int SoundStreamingPlayerOgg::_CloseOgg(void* source)
{
	//ファイルを閉じる処理をする関数です。
	//ここでは何もしていません。
    return 0;
}
long SoundStreamingPlayerOgg::_TellOgg(void* source)
{
	//ファイルの現在の位置を返す関数です。
	SoundStreamingPlayerOgg* player = (SoundStreamingPlayerOgg*)source;
	return player->reader_->GetFilePointer();
}

/**********************************************************
//SoundStreamingPlayerMp3
**********************************************************/
SoundStreamingPlayerMp3::SoundStreamingPlayerMp3()
{
	hAcmStream_ = NULL;
	acmStreamHeader_ = {};
	formatMp3_ = {};
	pcmBytePosition_ = 0;
	waveDataSize_ = 0;
	posMp3DataStart_ = 0;
	posMp3DataEnd_ = 0;
}
SoundStreamingPlayerMp3::~SoundStreamingPlayerMp3()
{
	Stop();
	thread_->Join();
	if(hAcmStream_ != NULL)
	{
		if(acmStreamHeader_.fdwStatus & ACMSTREAMHEADER_STATUSF_PREPARED)
			acmStreamUnprepareHeader(hAcmStream_, &acmStreamHeader_, 0);
		acmStreamClose(hAcmStream_, 0);

		delete[] acmStreamHeader_.pbSrc;
		delete[] acmStreamHeader_.pbDst;
	}
}

static int Layer3Bitrate(const BYTE* header)
{
	static const int mpeg1[] = {0,32,40,48,56,64,80,96,112,128,160,192,224,256,320,0};
	static const int mpeg2[] = {0,8,16,24,32,40,48,56,64,80,96,112,128,144,160,0};
	return ((header[1] & 0x18) == 0x18 ? mpeg1 : mpeg2)[header[2] >> 4];
}

bool SoundStreamingPlayerMp3::_CreateBuffer(gstd::ref_count_ptr<gstd::FileReader> reader)
{
	reader_ = reader;
	reader_->SetFilePointerBegin();

	int fileSize = reader->GetFileSize();
	if(fileSize < 64)return false;

	int offsetDataStart = 0;
	int dataSize = 0;
	unsigned char headerFile[10];
	reader->ReadExact(headerFile, sizeof(headerFile));
	if(memcmp(headerFile, "ID3", 3) == 0 ) 
	{
		// タグサイズを取得
		if((headerFile[6] | headerFile[7] | headerFile[8] | headerFile[9]) & 0x80)return false;
		DWORD tagSize =
			((headerFile[6] << 21) |
			(headerFile[7] << 14) |
			(headerFile[8] << 7) |
			(headerFile[9])) + 10;

		// データの位置、サイズを計算
		offsetDataStart = tagSize;
		dataSize = fileSize - offsetDataStart;
	}
	else
	{
		offsetDataStart = 0;

		// 末尾のタグに移動
		char tag[3];
		if(fileSize < 128 || !reader->Seek(fileSize - 128))return false;
		reader->ReadExact(tag, sizeof(tag));

		// データの位置、サイズを計算
		if (memcmp(tag, "TAG", 3) == 0)
			dataSize = fileSize - 128; // 末尾のタグを省く
		else
			dataSize = fileSize; // ファイル全体がMP3データ
	}

	if(dataSize < 4)return false;
	posMp3DataStart_ = offsetDataStart;
	posMp3DataEnd_ = posMp3DataStart_ + dataSize;

	if(!reader->Seek(offsetDataStart))return false;
	unsigned char headerData[4];
	reader->ReadExact(headerData, sizeof(headerData));

	if(!(headerData[0] == 0xFF && (headerData[1] & 0xF0) == 0xF0))
		return false;

	unsigned char version = (headerData[1] >> 3) & 0x03;
	unsigned char layer = (headerData[1] >> 1 ) & 0x03;

	// ビットレート
	if(version == 1 || layer != 1)return false;
	const int bitRate = Layer3Bitrate(headerData);

	//サンプリングレート
	const int sampleRateTable[][4] = {
		{ 44100, 48000, 32000, -1 }, // MPEG1
		{ 22050, 24000, 16000, -1 }, // MPEG2
		{ 11025, 12000, 8000, -1} // MPEG2.5
	};
	int indexSampleRate = 0;
	switch (version) 
	{
		case 0: indexSampleRate = 2; break;
		case 2: indexSampleRate = 1; break;
		case 3: indexSampleRate = 0; break;
	}
	int sampleRate = sampleRateTable[indexSampleRate][(headerData[2] >> 2) & 0x03];

	unsigned char padding = headerData[2] >> 1 & 0x01;
	unsigned char channel = headerData[3] >> 6;

	// サイズ取得
	if(bitRate <= 0 || sampleRate <= 0)return false;
	int mp3BlockSize = (((version == 3 ? 144 : 72) * bitRate * 1000) / sampleRate) + padding;
	if(dataSize < mp3BlockSize || !reader->Seek(posMp3DataStart_))return false;
	memcpy(frameHeader_, headerData, sizeof(frameHeader_));
	frameOffsets_.assign(1, posMp3DataStart_);
	lastSeekFrame_ = -1;

	formatMp3_.wfx.wFormatTag = WAVE_FORMAT_MPEGLAYER3;
	formatMp3_.wfx.nChannels = channel == 3 ? 1 : 2;
	formatMp3_.wfx.nSamplesPerSec = sampleRate;
	formatMp3_.wfx.nAvgBytesPerSec = (bitRate * 1000) / 8;
	formatMp3_.wfx.nBlockAlign = 1;
	formatMp3_.wfx.wBitsPerSample = 0;
	formatMp3_.wfx.cbSize = MPEGLAYER3_WFX_EXTRA_BYTES;

	formatMp3_.wID = MPEGLAYER3_ID_MPEG;
	formatMp3_.fdwFlags = padding ? MPEGLAYER3_FLAG_PADDING_ON : MPEGLAYER3_FLAG_PADDING_OFF;
	formatMp3_.nBlockSize = mp3BlockSize;
	formatMp3_.nFramesPerBlock = 1;
	formatMp3_.nCodecDelay = 1393;

	formatWave_.wFormatTag = WAVE_FORMAT_PCM;
	MMRESULT mmResSuggest = acmFormatSuggest(
		NULL, &formatMp3_.wfx, &formatWave_, sizeof(WAVEFORMATEX),
		ACM_FORMATSUGGESTF_WFORMATTAG
	);
	if(mmResSuggest != 0)
		return false;

	MMRESULT mmResStreamOpen = acmStreamOpen(
		&hAcmStream_, NULL, &formatMp3_.wfx, &formatWave_, NULL, 0, 0, 0);
	if(mmResStreamOpen != 0)
		return false;

	// A VBR frame may be larger than the first frame.
	const DWORD capacity = (version == 3 ? 144 * 320000 : 72 * 160000) / sampleRate + 1;
	DWORD waveBlockSize = 0;
	if(acmStreamSize(hAcmStream_, capacity, &waveBlockSize, ACM_STREAMSIZEF_SOURCE) ||
		acmStreamSize(hAcmStream_, dataSize, &waveDataSize_, ACM_STREAMSIZEF_SOURCE) ||
		!waveBlockSize || waveBlockSize > INT_MAX || !waveDataSize_ || !formatWave_.nBlockAlign ||
		!formatWave_.nAvgBytesPerSec || formatWave_.nAvgBytesPerSec > DSBSIZE_MAX / 2)return false;

	ZeroMemory(&acmStreamHeader_, sizeof(ACMSTREAMHEADER));
	acmStreamHeader_.cbStruct = sizeof(ACMSTREAMHEADER);
	acmStreamHeader_.cbSrcLength = capacity;
	acmStreamHeader_.pbSrc = new BYTE[acmStreamHeader_.cbSrcLength];
	acmStreamHeader_.pbDst = new BYTE[waveBlockSize];
	acmStreamHeader_.cbDstLength = waveBlockSize;

	MMRESULT mmResPrepareHeader = acmStreamPrepareHeader(hAcmStream_, &acmStreamHeader_, 0);
	if(mmResPrepareHeader != 0)
		return false;

	//Bufferの作製
	DirectSoundManager* soundManager = DirectSoundManager::GetBase();
	const DWORD streamBytes = 2 * formatWave_.nAvgBytesPerSec;
	bStreaming_ = waveDataSize_ > streamBytes;
	if(!bStreaming_){
		// ACM estimates the duration from the first bitrate. Check only the
		// first two seconds before committing to a fixed, resident buffer.
		const int samples = version == 3 ? 1152 : 576;
		bStreaming_ = _FindFrame(2 * sampleRate / samples) >= 0;
		if(!reader_->Seek(posMp3DataStart_))return false;
	}
	const DWORD sizeBuffer = bStreaming_ ? streamBytes : waveDataSize_;

	DSBUFFERDESC desc;
	ZeroMemory(&desc, sizeof(DSBUFFERDESC));
	desc.dwSize = sizeof(DSBUFFERDESC);
	desc.dwFlags = DSBCAPS_CTRLVOLUME | DSBCAPS_CTRLPAN | DSBCAPS_GETCURRENTPOSITION2 | DSBCAPS_GLOBALFOCUS  | DSBCAPS_CTRLPOSITIONNOTIFY|DSBCAPS_LOCSOFTWARE ;
	desc.dwBufferBytes = sizeBuffer;
	desc.lpwfxFormat = &formatWave_;
	HRESULT hrBuffer = soundManager->GetDirectSound()->CreateSoundBuffer(&desc,(LPDIRECTSOUNDBUFFER*)&pDirectSoundBuffer_,NULL);
	if(FAILED(hrBuffer))return false;

	//イベント作成
	if(bStreaming_ && !_CreateSoundEvent(formatWave_))return false;
	if(!bStreaming_)
	{
		sizeCopy_ = waveDataSize_;
		_CopyStream(0);
	}

	reader->Seek(posMp3DataStart_);
	return true;
}
SoundStreamingPlayer::PcmRead SoundStreamingPlayerMp3::_ReadPcm(char* out, int count)
{
	const int block = formatWave_.nBlockAlign;
	if(!block || !formatWave_.nAvgBytesPerSec)return {0, true};
	if(timeLoopEnd_ > 0)
	{
		// Compare absolute PCM offsets. Subtracting seconds and truncating
		// after each decode can end a loop one sample frame early.
		const double remaining = WaveOffset(timeLoopEnd_, formatWave_) - pcmBytePosition_;
		if(!(remaining > 0))return {0, false};
		if(remaining < count)count = static_cast<int>(remaining) / block * block;
	}
	const int n = count ? _ReadAcmStream(out, count) : 0;
	if(n < 0 || n > count)return {0, true};
	pcmBytePosition_ += n;
	return {n, false};
}
// Bitrate and padding can change at each frame. Keep the MPEG version,
// layer and sampling frequency fixed for the lifetime of the ACM stream.
int SoundStreamingPlayerMp3::_FrameBytes(const BYTE* header) const
{
	if(header[0] != 0xff || (header[1] & 0xfe) != (frameHeader_[1] & 0xfe) ||
		(header[2] & 0x0c) != (frameHeader_[2] & 0x0c))return 0;
	const int rate = Layer3Bitrate(header);
	if(!rate)return 0;
	const int scale = (header[1] & 0x18) == 0x18 ? 144000 : 72000;
	return scale * rate / formatMp3_.wfx.nSamplesPerSec + ((header[2] >> 1) & 1);
}

// Decode builds a sparse index. For a forward seek, extend it on demand
// without loading the entire file. The caller restores the cursor on failure.
int SoundStreamingPlayerMp3::_FindFrame(int target)
{
	if(!target)return posMp3DataStart_;
	const int checkpoint = (std::min)(target / FRAME_STRIDE, int(frameOffsets_.size()) - 1);
	int pos = frameOffsets_[checkpoint];
	if(target == checkpoint * FRAME_STRIDE)return pos;
	BYTE window[16384];
	int first = pos, count = 0;
	for(int i=checkpoint * FRAME_STRIDE; ; ++i){
		if(posMp3DataEnd_ - pos < 4)return -1;
		if(pos - first > count - 4){
			first = pos;
			count = (std::min)(int(sizeof(window)), posMp3DataEnd_ - pos);
			if(!reader_->Seek(pos) || reader_->Read(window, count) != count)return -1;
		}
		const int bytes = _FrameBytes(window + (pos - first));
		if(!bytes || bytes > posMp3DataEnd_ - pos)return -1;
		if(i % FRAME_STRIDE == 0 && i / FRAME_STRIDE == frameOffsets_.size())
			frameOffsets_.push_back(pos);
		if(i == target)return pos;
		pos += bytes;
	}
}
int SoundStreamingPlayerMp3::_ReadAcmStream(char* pBuffer, int size)
{
	int sizeWrite = 0;
	if(bufDecode_ != NULL)
	{
		//前回デコード分を書き込み
		sizeWrite = (std::min)(size, bufDecode_->Remaining());
		bufDecode_->Read(pBuffer, sizeWrite);
		if(bufDecode_->Remaining())return sizeWrite;
		bufDecode_ = NULL;
		pBuffer += sizeWrite;
		size -= sizeWrite;
		if(!size)return sizeWrite;
	}

	//デコード
	while(true)
	{
		const DWORD capacity = acmStreamHeader_.cbSrcLength;
		BYTE* src = acmStreamHeader_.pbSrc;
		const int pos = reader_->GetFilePointer();
		if(pos < posMp3DataStart_ || posMp3DataEnd_ - pos < 4 || reader_->Read(src,4) != 4)return sizeWrite;
		const int bytes = _FrameBytes(src);
		if(bytes < 4 || bytes > capacity || bytes > posMp3DataEnd_ - pos ||
			reader_->Read(src + 4, bytes - 4) != bytes - 4)return sizeWrite;
		if(nextFrame_ % FRAME_STRIDE == 0 && nextFrame_ / FRAME_STRIDE == frameOffsets_.size())
			frameOffsets_.push_back(pos);
		++nextFrame_;
		acmStreamHeader_.cbSrcLength = bytes;
		MMRESULT mmRes = acmStreamConvert(hAcmStream_, &acmStreamHeader_, ACM_STREAMCONVERTF_BLOCKALIGN);
		acmStreamHeader_.cbSrcLength = capacity;
		if(mmRes != 0 || acmStreamHeader_.cbDstLengthUsed > acmStreamHeader_.cbDstLength)return sizeWrite;
		if(acmStreamHeader_.cbDstLengthUsed > 0)break;
	}

	int sizeDecode = acmStreamHeader_.cbDstLengthUsed;
	int copySize = (std::min)(size, sizeDecode);
	memcpy(pBuffer, acmStreamHeader_.pbDst, copySize);
	if(sizeDecode > copySize)
	{
		//今回余った分を、次回用にバッファリング
		int newSize = sizeDecode - copySize;
		bufDecode_ = new gstd::ByteBuffer();
		bufDecode_->SetSize(newSize);
		memcpy(bufDecode_->GetPointer(), acmStreamHeader_.pbDst + copySize, newSize);
	}
	sizeWrite += copySize;

	return sizeWrite;
}

bool SoundStreamingPlayerMp3::Seek(double time)
{
	Lock lock(lock_);
	const DWORD pcmBlock = acmStreamHeader_.cbDstLength;
	const DWORD mp3Block = acmStreamHeader_.cbSrcLength;
	const DWORD rate = formatMp3_.wfx.nAvgBytesPerSec;
	if(reader_ == NULL || !pcmBlock || !mp3Block || !rate || !formatWave_.nAvgBytesPerSec ||
		posMp3DataStart_ < 0 || posMp3DataEnd_ <= posMp3DataStart_ || !(time >= 0))return false;

	const int length = posMp3DataEnd_ - posMp3DataStart_;
	const bool mpeg = formatMp3_.wfx.nSamplesPerSec != 0;
	const double seconds = mpeg ?
		((frameHeader_[1] & 0x18) == 0x18 ? 1152.0 : 576.0) / formatMp3_.wfx.nSamplesPerSec :
		double(pcmBlock) / formatWave_.nAvgBytesPerSec;
	const double index = floor(time / seconds + 0.5);
	if(!(index >= 0 && index < length / 4))return false;
	const int original = reader_->GetFilePointer();
	if(original < 0)return false;
	const int target = static_cast<int>(index);
	int pos;
	// Repeated loops need the same file offset even after decoding advances.
	if(mpeg)pos = target == lastSeekFrame_ ? lastSeekOffset_ : _FindFrame(target);
	else{
		if(index * mp3Block >= length)return false;
		pos = posMp3DataStart_ + target * mp3Block;
	}
	if(pos < 0 || !reader_->Seek(pos)){
		reader_->Seek(original);
		return false;
	}
	// Cache only a successful seek. A failed request must preserve the loop.
	if(mpeg){
		lastSeekFrame_ = target;
		lastSeekOffset_ = pos;
	}
	nextFrame_ = target;
	bufDecode_ = NULL;
	pcmBytePosition_ = static_cast<ULONGLONG>(target) * (mpeg ?
		((frameHeader_[1] & 0x18) == 0x18 ? 1152u : 576u) * formatWave_.nBlockAlign : pcmBlock);
	return true;
}
