#include "../../GcLib/gstd/FileSearch.hpp"
#include "../../GcLib/gstd/ScriptSource.hpp"
#include "../../GcLib/gstd/EditorRun.hpp"
#include"DnhCommon.hpp"
#include"DnhGcLibImpl.hpp"

/**********************************************************
//ScriptInformation
**********************************************************/
const std::wstring ScriptInformation::DEFAULT = L"DEFAULT";

ref_count_ptr<ScriptInformation> ScriptInformation::CreateScriptInformation(std::wstring pathScript, bool bNeedHeader,
	const gstd::ScriptEncoding::Overrides& choices)
{
	ref_count_ptr<FileReader> reader = FileManager::GetBase()->GetFileReader(pathScript);
	if(reader == NULL || !reader->Open())
	{
		Logger::WriteTop(ErrorUtility::GetFileNotFoundErrorMessage(pathScript));
		return NULL;
	}

	std::vector<char> source;
	ScriptSource::Read(*reader.GetPointer(), reader->GetFileSize(), pathScript, source, false);
	auto input = ScriptEncoding::Prepare(std::move(source), 0,
		ScriptEncoding::Choice(choices, PathProperty::GetUnique(pathScript)));
	return CreateScriptInformation(pathScript, L"", input, bNeedHeader);
}
ref_count_ptr<ScriptInformation> ScriptInformation::CreateScriptInformation(std::wstring pathScript, std::wstring pathArchive, std::string source, bool bNeedHeader)
{
	// Listing a directory or an archive can encounter unrelated, truncated
	// files. Keep a bad entry local to this metadata probe.
	ScriptEncoding::Source input;
	try {
		input = ScriptEncoding::Prepare(std::vector<char>(source.begin(), source.end()));
	} catch (gstd::wexception&) {
		return NULL;
	}
	return CreateScriptInformation(pathScript, pathArchive, input, bNeedHeader);
}

ref_count_ptr<ScriptInformation> ScriptInformation::CreateScriptInformation(std::wstring pathScript, std::wstring pathArchive,
	gstd::ScriptEncoding::Source& input, bool bNeedHeader)
{
	ref_count_ptr<ScriptInformation> res = NULL;
	auto version = input.version;
	if(!version.Accepted())
	{
		const auto& error = version.error;
		// Listing a directory may examine unrelated files. Only a selected
		// entry point may fail the active v1 session.
		auto* run = EditorRun::Current();
		if(run && (pathScript == run->script || pathScript == run->player))
			run->Reject(pathScript, error);
		Logger::WriteTop(pathScript + L"(" + std::to_wstring(error.line) + L"): " + error.message);
		return NULL;
	}

	Scanner scanner(input.bytes);
	int encoding = scanner.GetEncoding();
	try
	{
		bool bScript = false;
		int type = TYPE_SINGLE;
		if(!bNeedHeader)
		{
			type = TYPE_UNKNOWN;
			bScript = true;
		}
		std::wstring idScript = L"";
		std::wstring title = L"";
		std::wstring text = L"";
		std::wstring pathImage = L"";
		std::wstring pathSystem = DEFAULT;
		std::wstring pathBackground = DEFAULT;
		std::wstring pathBGM = DEFAULT;
		std::vector<std::wstring> listPlayer;
		std::wstring replayName = L"";

		while(scanner.HasNext())
		{
			Token& tok = scanner.NextScriptToken();
			if(tok.GetType() == Token::TK_EOF)//Eofの識別子が来たらファイルの調査終了
			{
				break;
			}
			else if(tok.GetType() == Token::TK_SHARP)
			{
				tok = scanner.Next();
				std::wstring element = tok.GetElement();
				bool bShiftJisDanmakufu = false;
				if(encoding == Encoding::SHIFT_JIS)
				{
					int start = tok.GetStartPointer();
					int end = tok.GetEndPointer();
					static const std::string marker = StringUtility::ConvertWideToMulti(L"東方弾幕風", Encoding::CP_SHIFT_JIS);
					bShiftJisDanmakufu = scanner.CompareMemory(start, end, marker.c_str());
				}

				if(element == L"東方弾幕風" || element == L"TouhouDanmakufu" || bShiftJisDanmakufu)
				{
					bScript = true;
					if(scanner.Next().GetType() != Token::TK_OPENB)continue;
					tok = scanner.Next();
					std::wstring strType = tok.GetElement();
					if(scanner.Next().GetType() != Token::TK_CLOSEB)throw gstd::wexception();

					if(strType == L"Single")type = TYPE_SINGLE;
					else if(strType == L"Plural")type = TYPE_PLURAL;
					else if(strType == L"Stage")type = TYPE_STAGE;
					else if(strType == L"Package")type = TYPE_PACKAGE;
					else if(strType == L"Player")type = TYPE_PLAYER;
					else if(!bNeedHeader)throw gstd::wexception();
				}
				else if(element == L"ID")
				{
					idScript = _GetString(scanner);
				}
				else if(element == L"Title")
				{
					title = _GetString(scanner);
				}
				else if(element == L"Text")
				{
					text = _GetString(scanner);
				}
				else if(element == L"Image")
				{
					pathImage = _GetString(scanner);
				}
				else if(element == L"System")
				{
					pathSystem = _GetString(scanner);
				}
				else if(element == L"Background")
				{
					pathBackground = _GetString(scanner);
				}
				else if(element == L"BGM")
				{
					pathBGM = _GetString(scanner);
				}
				else if(element == L"Player")
				{
					listPlayer = _GetStringList(scanner);
				}
				else if(element == L"ReplayName")
				{
					replayName = _GetString(scanner);
				}
			}
		}

		if(bScript)
		{
			//IDがなかった場合はしょうがないのでファイル名にする。
			if(idScript.size() == 0)
				idScript = PathProperty::GetFileNameWithoutExtension(pathScript);

			if(replayName.size() == 0)
			{
				replayName = idScript;
				if(replayName.size() > 8)
					replayName = replayName.substr(0, 8);
			}

			if(pathImage.size() > 2)
			{
				if(pathImage[0] == L'.' &&
					(pathImage[1] == L'/' || pathImage[1] == L'\\'))
				{
					pathImage = pathImage.substr(2);
					pathImage = PathProperty::GetFileDirectory(pathScript) + pathImage;
				}
			}

			res = new ScriptInformation();
			res->version_ = std::move(version);
			res->SetScriptPath(pathScript);
			res->SetArchivePath(pathArchive);
			res->SetType(type);

			res->SetID(idScript);
			res->SetTitle(title);
			res->SetText(text);
			res->SetImagePath(pathImage);
			res->SetSystemPath(pathSystem);
			res->SetBackgroundPath(pathBackground);
			res->SetBgmPath(pathBGM);
			res->SetPlayerList(listPlayer);
			res->SetReplayName(replayName);
		}
	}
	catch(...)
	{
		res = NULL;
	}

	return res;
}
bool ScriptInformation::IsExcludeExtention(std::wstring ext)
{
	bool res = false;
	if(ext == L".dat" || ext == L".mid" || ext == L".wav" || ext == L".mp3" || ext == L".ogg" ||
		ext == L".bmp" || ext == L".png" || ext == L"jpg" ||
		ext == L".mqo" || ext == L".elem")
	{
		res = true;
	}
	return res;
}
std::wstring ScriptInformation::_GetString(Scanner& scanner)
{
	std::wstring res = DEFAULT;
	scanner.CheckType(scanner.Next(), Token::TK_OPENB);
	Token& tok = scanner.Next();
	if(tok.GetType() == Token::TK_STRING)
	{
		res = tok.GetString();
	}
	scanner.CheckType(scanner.Next(), Token::TK_CLOSEB);
	return res;
}
std::vector<std::wstring> ScriptInformation::_GetStringList(Scanner& scanner)
{
	std::vector<std::wstring> res;
	scanner.CheckType(scanner.Next(), Token::TK_OPENB);
	while(true) 
	{
		Token& tok = scanner.Next();
		int type = tok.GetType();
		if(type == Token::TK_CLOSEB)break;
		else if(type == Token::TK_STRING)
		{
			std::wstring wstr = tok.GetString();
			res.push_back(wstr);
		}
	}
	return res;
}
std::vector<ref_count_ptr<ScriptInformation> > ScriptInformation::CreatePlayerScriptInformationList()
{
	std::vector<ref_count_ptr<ScriptInformation> > res;
	std::vector<std::wstring> listPlayerPath = GetPlayerList();
	std::wstring dirInfo = PathProperty::GetFileDirectory(GetScriptPath());
	for(int iPath = 0 ; iPath < listPlayerPath.size() ; iPath++)
	{
		std::wstring pathPlayer = listPlayerPath[iPath];
		std::wstring path = EPathProperty::ExtendRelativeToFull(dirInfo, pathPlayer);

		ref_count_ptr<FileReader> reader = FileManager::GetBase()->GetFileReader(path);
		if(reader == NULL || !reader->Open())
		{
			Logger::WriteTop(ErrorUtility::GetFileNotFoundErrorMessage(path));
			continue;
		}

		std::string source = "";
		int size = reader->GetFileSize();
		source.resize(size);
		reader->Read(&source[0], size);
		
		ref_count_ptr<ScriptInformation> info = 
			ScriptInformation::CreateScriptInformation(path, L"", source);
		if(info != NULL && info->GetType() == ScriptInformation::TYPE_PLAYER)
		{
			res.push_back(info);
		}
	}
	return res;
}
std::vector<ref_count_ptr<ScriptInformation> > ScriptInformation::CreateScriptInformationList(std::wstring path, bool bNeedHeader)
{
	std::vector<ref_count_ptr<ScriptInformation> > res;
	File file(path);
	if(!file.Open())return res;
	if(HEADER_ARCHIVEFILE.empty() || HEADER_ARCHIVEFILE.size() > INT_MAX ||
		file.GetSize() < static_cast<int>(HEADER_ARCHIVEFILE.size()))return res;

	std::string header;
	header.resize(HEADER_ARCHIVEFILE.size());
	if(file.Read(&header[0], static_cast<DWORD>(header.size())) != header.size())return res;
	if(header == HEADER_ARCHIVEFILE)
	{
		file.Close();

		ArchiveFile archive(path);
		if(!archive.Open())return res;

		std::multimap<std::wstring, ref_count_ptr<ArchiveFileEntry> > mapEntry = archive.GetEntryMap();
		std::multimap<std::wstring, ref_count_ptr<ArchiveFileEntry> >::iterator itr = mapEntry.begin();
		for(; itr != mapEntry.end() ; itr++)
		{
			//明らかに関係なさそうな拡張子は除外
			ref_count_ptr<ArchiveFileEntry> entry = itr->second;
			std::wstring dir = PathProperty::GetFileDirectory(path);
			std::wstring tPath = dir + entry->GetDirectory() + entry->GetName();

			std::wstring ext = PathProperty::GetFileExtension(tPath);
			if(ScriptInformation::IsExcludeExtention(ext))continue;

			ref_count_ptr<gstd::ByteBuffer> buffer = ArchiveFile::CreateEntryBuffer(entry);
			std::string source = "";
			if(buffer == NULL)continue;
			int size = buffer->GetSize();
			source.resize(size);
			buffer->Read(&source[0], size);

			ref_count_ptr<ScriptInformation> info = CreateScriptInformation(tPath, path, source, bNeedHeader);
			if(info != NULL)
				res.push_back(info);
		}
	}
	else
	{

		//明らかに関係なさそうな拡張子は除外
		std::wstring ext = PathProperty::GetFileExtension(path);
		if(ScriptInformation::IsExcludeExtention(ext))return res;

		file.SetFilePointerBegin();
		std::string source = "";
		int size = file.GetSize();
		source.resize(size);
		if(file.Read(&source[0], size) != size)return res;

		ref_count_ptr<ScriptInformation> info = CreateScriptInformation(path, L"", source, bNeedHeader);
		if(info != NULL)
			res.push_back(info);
	}

	return res;
}
std::vector<ref_count_ptr<ScriptInformation> > ScriptInformation::FindPlayerScriptInformationList(std::wstring dir)
{
	std::vector<ref_count_ptr<ScriptInformation> > res;
	WIN32_FIND_DATA data;
	std::wstring findDir = dir + L"*.*";
	gstd::FileSearch search(findDir.c_str(), data);
	if(!search.valid())return res;
	do 
	{
		std::wstring name = data.cFileName;
		if((data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && 
			(name != L".." && name != L"."))
		{
			//ディレクトリ
			std::wstring tDir = dir + name;
			tDir += L"\\";

			std::vector<ref_count_ptr<ScriptInformation> > list = FindPlayerScriptInformationList(tDir);
			for(std::vector<ref_count_ptr<ScriptInformation> >::iterator itr = list.begin() ; itr != list.end() ; itr++)
			{
				res.push_back(*itr);
			}
			continue;
		}
		if(wcscmp(data.cFileName, L"..")==0 || wcscmp(data.cFileName, L".")==0)
			continue;

		//ファイル
		std::wstring path = dir + name;

		//スクリプト解析
		std::vector<ref_count_ptr<ScriptInformation> > listInfo = CreateScriptInformationList(path, true);
		for(int iInfo = 0 ; iInfo < listInfo.size() ; iInfo++)
		{
			ref_count_ptr<ScriptInformation> info = listInfo[iInfo];
			if(info != NULL && info->GetType() == ScriptInformation::TYPE_PLAYER)
			{
				res.push_back(info);
			}
		}

	}while(search.next(data));

	return res;
}

/**********************************************************
//ErrorDialog
**********************************************************/
HWND ErrorDialog::hWndParentStatic_ = NULL;
ErrorDialog::ErrorDialog(HWND hParent)
{
	hParent_ = hParent;
}
LRESULT ErrorDialog::_WindowProcedure(HWND hWnd,UINT uMsg,WPARAM wParam,LPARAM lParam)
{
	switch (uMsg)
	{
		case WM_DESTROY:
		{
			_FinishMessageLoop();
			break;
		}
		case WM_CLOSE:
			DestroyWindow(hWnd_);
			break;
		case WM_KEYDOWN:
			if( wParam == VK_RETURN)
			{
				DestroyWindow(hWnd_);
			}
			break;
		case WM_COMMAND:
		{
			int param = wParam & 0xffff;
			if(param == button_.GetWindowId())
			{
				DestroyWindow(hWnd_);
			}

			break;
		}
		case WM_SIZE:
		{
			RECT rect;
			::GetClientRect(hWnd_, &rect);
			int wx = rect.left;
			int wy = rect.top;
			int wWidth = rect.right-rect.left;
			int wHeight = rect.bottom-rect.top;
			
			RECT rcButton = button_.GetClientRect();
			int widthButton = rcButton.right - rcButton.left;
			int heightButton = rcButton.bottom - rcButton.top;
			button_.SetBounds(wWidth / 2 - widthButton / 2, wHeight - heightButton - 8 , widthButton, heightButton);

			edit_.SetBounds(wx+8, wy+8, wWidth-16, wHeight- heightButton - 24);

			break;
		}

	}
	return _CallPreviousWindowProcedure(hWnd, uMsg, wParam, lParam);
}
bool ErrorDialog::ShowModal(std::wstring msg)
{
	HINSTANCE hInst = ::GetModuleHandle(NULL);
	std::wstring wName = L"ErrorWindow";

	WNDCLASSEX wcex;
	ZeroMemory(&wcex,sizeof(wcex));
	wcex.cbSize=sizeof(WNDCLASSEX); 
	wcex.lpfnWndProc=(WNDPROC)WindowBase::_StaticWindowProcedure;
	wcex.hInstance=hInst;
	wcex.hIcon=NULL;
	wcex.hCursor=LoadCursor(NULL, IDC_ARROW);
	wcex.hbrBackground=(HBRUSH)(COLOR_WINDOW);
	wcex.lpszMenuName=NULL;
	wcex.lpszClassName=wName.c_str();
	wcex.hIconSm=NULL;
	RegisterClassEx(&wcex);

   	hWnd_=::CreateWindow(wcex.lpszClassName,
		wName.c_str(),
		WS_OVERLAPPEDWINDOW  ,
		0,0,480,320,hParent_,(HMENU)NULL,hInst,NULL);
	::ShowWindow(hWnd_, SW_HIDE);
	this->Attach(hWnd_);


	gstd::WEditBox::Style styleEdit;
	styleEdit.SetStyle(WS_CHILD | WS_VISIBLE |
		ES_MULTILINE|ES_READONLY|ES_AUTOHSCROLL|ES_AUTOVSCROLL|
		WS_HSCROLL | WS_VSCROLL);
	styleEdit.SetStyleEx(WS_EX_CLIENTEDGE);
	edit_.Create(hWnd_, styleEdit);
	edit_.SetText(msg);

	button_.Create(hWnd_);
	button_.SetText(L"OK");
	button_.SetBounds(0, 0, 88, 20);

	MoveWindowCenter();
	SetWindowVisible(true);
	gstd::FpsController::TraceScope timing(gstd::FpsController::TraceScope::ErrorDialogWait);
	_RunMessageLoop();
	return true;
}

/**********************************************************
//DnhConfiguration
**********************************************************/
const int DnhConfiguration::VERSION = 1;
DnhConfiguration::DnhConfiguration()
{
	modeScreen_ = DirectGraphics::SCREENMODE_WINDOW;
	sizeWindow_ = WINDOW_SIZE_640x480;
	fpsType_ = FPS_NORMAL;

	//キー登録
	padIndex_ = 0;
	mapKey_[EDirectInput::KEY_LEFT] = new VirtualKey(DIK_LEFT, 0, 0);//キーボード「←」とジョイパッド「←」を登録
	mapKey_[EDirectInput::KEY_RIGHT] = new VirtualKey(DIK_RIGHT, 0, 1);//キーボード「→」とジョイパッド「→」を登録
	mapKey_[EDirectInput::KEY_UP] = new VirtualKey(DIK_UP, 0, 2);//キーボード「↑」とジョイパッド「↑」を登録
	mapKey_[EDirectInput::KEY_DOWN] = new VirtualKey(DIK_DOWN, 0, 3);	//キーボード「↓」とジョイパッド「↓」を登録

	mapKey_[EDirectInput::KEY_OK] = new VirtualKey(DIK_Z, 0, 5);
	mapKey_[EDirectInput::KEY_CANCEL] = new VirtualKey(DIK_X, 0, 6);	

	mapKey_[EDirectInput::KEY_SHOT] = new VirtualKey(DIK_Z, 0, 5);
	mapKey_[EDirectInput::KEY_BOMB] = new VirtualKey(DIK_X, 0, 6);
	mapKey_[EDirectInput::KEY_SLOWMOVE] = new VirtualKey(DIK_LSHIFT, 0, 7);
	mapKey_[EDirectInput::KEY_USER1] = new VirtualKey(DIK_C, 0, 8);
	mapKey_[EDirectInput::KEY_USER2] = new VirtualKey(DIK_V, 0, 9);

	mapKey_[EDirectInput::KEY_PAUSE] = new VirtualKey(DIK_ESCAPE, 0, 10);

	bLogWindow_ = false;
	bLogFile_ = false;
	bMouseVisible_ = true;

	screenWidth_ = 640;
	screenHeight_ = 480;

	if(auto* run = EditorRun::Current()){
		if(!LoadConfigFile())run->Fail(3, L"Invalid configuration", run->config);
		SetBenchmark(NORMAL_PLAY, ALL_CASES);
		SetPlayProfile(0);
		bLogFile_ = bLogWindow_ = false;
	}else{
		LoadConfigFile();
		_LoadDefintionFile();
	}
}
DnhConfiguration::~DnhConfiguration()
{
}
bool DnhConfiguration::_LoadDefintionFile()
{
	std::wstring path = PathProperty::GetModuleDirectory() + L"th_dnh.def";
	PropertyFile prop;
	if(!prop.Load(path))return false;

	pathPackageScript_ = prop.GetString(L"package.script.main", L"");
	if(pathPackageScript_.size() > 0)
	{
		pathPackageScript_ = PathProperty::GetModuleDirectory() + pathPackageScript_;
	}

	windowTitle_ = prop.GetString(L"window.title", L"");

	screenWidth_ = prop.GetInteger(L"screen.width", 640);
	screenWidth_ = max(screenWidth_, 640);
	screenWidth_ = min(screenWidth_, 1920);

	screenHeight_ = prop.GetInteger(L"screen.height", 480);
	screenHeight_ = max(screenHeight_, 480);
	screenHeight_ = min(screenHeight_, 1200);

	return true;
}
namespace { constexpr int MaxKeyMappings = 65536; }
void DnhConfiguration::SetBenchmark(int mode, int scenario)
{
	bool valid = mode >= NORMAL_PLAY && mode <= BENCH_FREE && scenario >= 0 && scenario < CASE_COUNT;
	benchmarkMode_ = valid ? mode : NORMAL_PLAY;
	benchmarkCase_ = valid ? scenario : ALL_CASES;
}
void DnhConfiguration::ApplyBenchmarkProfile()
{
	if(!benchmarkMode_)return;
	screenWidth_ = 640;
	screenHeight_ = 480;
	sizeWindow_ = WINDOW_SIZE_640x480;
	modeScreen_ = DirectGraphics::SCREENMODE_WINDOW;
	fpsType_ = FPS_NORMAL;
	bLogWindow_ = bLogFile_ = false;
	bMouseVisible_ = true;
}
bool DnhConfiguration::LoadConfigFile()
{
	SetBenchmark(NORMAL_PLAY, ALL_CASES);
	playProfile_ = 0;
	std::wstring path = EditorRun::Current() ? EditorRun::Current()->config : PathProperty::GetModuleDirectory() + L"config.dat";
	RecordBuffer record;
	bool res = record.ReadFromFile(path);
	if(!res)return false;

	int version = record.GetRecordAsInteger("version");
	if(version != VERSION)return false;

	int screen, window, fps;
	if(!record.GetRecord("modeScreen", screen) || !record.GetRecord("sizeWindow", window) ||
		!record.GetRecord("fpsType", fps) || screen < 0 || screen > DirectGraphics::SCREENMODE_WINDOW ||
		window < 0 || window > WINDOW_SIZE_1920x1200 || fps < 0 || fps > FPS_AUTO){
		Logger::WriteTop(path + L": invalid display settings");
		return false;
	}
	int bytes = record.GetRecordAsInteger("mapKey_size");
	if(bytes < 4 || bytes != record.GetEntrySize("mapKey") || bytes > 4 + 16*MaxKeyMappings){
		Logger::WriteTop(path + L": invalid key mapping size");
		return false;
	}
	ByteBuffer bufKey;
	bufKey.SetSize(bytes);
	if(!record.GetRecord("mapKey", bufKey.GetPointer(), bytes))return false;
	int count = bufKey.ReadInteger();
	if(count < 0 || count > MaxKeyMappings || bytes != 4 + 16*count){
		Logger::WriteTop(path + L": invalid key mapping count");
		return false;
	}
	if(count == mapKey_.size()){
		decltype(mapKey_) keys;
		for(int i = 0; i < count; ++i){
			int id = bufKey.ReadInteger();
			int code = bufKey.ReadInteger();
			int pad = bufKey.ReadInteger();
			int button = bufKey.ReadInteger();
			if(!mapKey_.count(id) || keys.count(id)){
				Logger::WriteTop(path + L": invalid key mapping ID");
				return false;
			}
			keys[id] = new VirtualKey(code, pad, button);
		}
		mapKey_.swap(keys);
	}
	modeScreen_ = screen;
	sizeWindow_ = window;
	fpsType_ = fps;
	int level = 0;
	if(record.GetEntryType("playProfile") == RecordEntry::TYPE_INTEGER &&
		record.GetRecord("playProfile", level))SetPlayProfile(level);
	int mode, scenario;
	if(record.GetEntryType("benchmarkMode") == RecordEntry::TYPE_INTEGER &&
		record.GetEntryType("benchmarkCase") == RecordEntry::TYPE_INTEGER &&
		record.GetRecord("benchmarkMode", mode) && record.GetRecord("benchmarkCase", scenario))
		SetBenchmark(mode, scenario);

	if(record.IsExists("padIndex"))
		padIndex_ = record.GetRecordAsInteger("padIndex");

	bLogWindow_ = record.GetRecordAsBoolean("bLogWindow");
	bLogFile_ = record.GetRecordAsBoolean("bLogFile");
	if(record.IsExists("bMouseVisible"))
		bMouseVisible_ = record.GetRecordAsBoolean("bMouseVisible");

	return res;
}
bool DnhConfiguration::SaveConfigFile()
{
	if(EditorRun::Current())return false;
	std::wstring path = PathProperty::GetModuleDirectory() + L"config.dat";
	RecordBuffer record;
	record.SetRecordAsInteger("version", VERSION);

	record.SetRecordAsInteger("modeScreen", modeScreen_);
	record.SetRecordAsInteger("sizeWindow", sizeWindow_);
	record.SetRecordAsInteger("fpsType", fpsType_);
	if(playProfile_)record.SetRecordAsInteger("playProfile", playProfile_);
	if(benchmarkMode_ || benchmarkCase_){
		record.SetRecordAsInteger("benchmarkMode", benchmarkMode_);
		record.SetRecordAsInteger("benchmarkCase", benchmarkCase_);
	}

	record.SetRecordAsInteger("padIndex", padIndex_);
	ByteBuffer bufKey;
	if(mapKey_.size() > MaxKeyMappings)return false;
	bufKey.WriteInteger(static_cast<int>(mapKey_.size()));
	std::map<int, ref_count_ptr<VirtualKey> >::iterator itrKey = mapKey_.begin();
	for(; itrKey != mapKey_.end(); itrKey++)
	{
		int id = itrKey->first;
		ref_count_ptr<VirtualKey> vk = itrKey->second;
		
		bufKey.WriteInteger(id);
		bufKey.WriteInteger(vk->GetKeyCode());
		bufKey.WriteInteger(padIndex_);
		bufKey.WriteInteger(vk->GetPadButton());
	}
	record.SetRecordAsInteger("mapKey_size", bufKey.GetSize());
	record.SetRecord("mapKey", bufKey.GetPointer(), bufKey.GetSize());

	record.SetRecordAsBoolean("bLogWindow", bLogWindow_);
	record.SetRecordAsBoolean("bLogFile", bLogFile_);
	record.SetRecordAsBoolean("bMouseVisible", bMouseVisible_);

	return record.WriteToFile(path);
}
ref_count_ptr<VirtualKey> DnhConfiguration::GetVirtualKey(int id)
{
	if(mapKey_.find(id) == mapKey_.end())return NULL;

	ref_count_ptr<VirtualKey> res = mapKey_[id];
	return res;
}
