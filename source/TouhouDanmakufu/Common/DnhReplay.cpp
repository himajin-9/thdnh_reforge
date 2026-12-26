#include"DnhReplay.hpp"
#include "../../GcLib/gstd/PlayProfile.hpp"
#include"DnhGcLibImpl.hpp"

/**********************************************************
//ReplayInformation
**********************************************************/
ReplayInformation::ReplayInformation() : totalScore_(0), fpsAvarage_(0), date_{}
{
	userData_ = new ScriptCommonData();
}
ReplayInformation::~ReplayInformation()
{
}
std::vector<int> ReplayInformation::GetStageIndexList()
{
	std::vector<int> res;
	res.reserve(mapStageData_.size());
	// mapStageData_ already iterates in ascending stage order.
	for(const auto& stage : mapStageData_)res.push_back(stage.first);
	return res;
}
std::wstring ReplayInformation::GetDateAsString()
{
	std::wstring res = StringUtility::Format(
		L"%04d/%02d/%02d %02d:%02d",
		date_.wYear, date_.wMonth, date_.wDay,
		date_.wHour, date_.wMinute
	);

	return res;
}
void ReplayInformation::SetUserData(std::string key, gstd::value val)
{
	userData_->SetValue(key, val);
}
gstd::value ReplayInformation::GetUserData(std::string key)
{
	gstd::value res = userData_->GetValue(key);
	return res;
}
bool ReplayInformation::IsUserDataExists(std::string key)
{
	bool res = userData_->IsExists(key);
	return res;
}

namespace {
	static_assert(sizeof(_int64) == 8, "Replay counters require eight bytes");
	constexpr int MaxReplayStages = 65536;
	constexpr int MaxReplayFpsSamples = 1000000;

	template<class T>
	void WriteReplayList(RecordBuffer& rec, const char* countKey, const char* key, int limit, std::vector<T>& list)
	{
		if(list.size() > limit || list.size() > INT_MAX / sizeof(T))
			throw wexception(L"Replay list too large");
		rec.SetRecordAsInteger(countKey, static_cast<int>(list.size()));
		rec.SetRecord(key, list.data(), static_cast<DWORD>(sizeof(T) * list.size()));
	}
}

bool ReplayInformation::SaveToFile(std::wstring scriptPath, int index, std::wstring userName)
{
	PlayProfile::Scope timing(PlayProfile::ReplaySave);
	std::wstring dir = EPathProperty::GetReplaySaveDirectory(scriptPath);
	std::wstring scriptName = PathProperty::GetFileNameWithoutExtension(scriptPath);
	std::wstring path = dir + scriptName + StringUtility::Format(L"_replay%02d.dat", index);

	//フォルダ作成
	File fDir(dir);
	fDir.CreateDirectory();

	RecordBuffer rec;
	rec.SetRecordAsInteger("version", 1);
	rec.SetRecordAsStringW("playerScriptID", playerScriptID_);
	rec.SetRecordAsStringW("playerScriptFileName", playerScriptFileName_);
	rec.SetRecordAsStringW("playerScriptReplayName", playerScriptReplayName_);

	rec.SetRecordAsStringW("comment", comment_);
	rec.SetRecordAsStringW("userName", userName);
	rec.SetRecord("totalScore", totalScore_);
	rec.SetRecordAsDouble("fpsAvarage", fpsAvarage_);
	rec.SetRecord("date", date_);
	
	RecordBuffer recUserData;
	userData_->WriteRecord(recUserData);
	rec.SetRecordAsRecordBuffer("userData", recUserData);

	std::vector<int> listStage = GetStageIndexList();
	WriteReplayList(rec, "stageCount", "stageIndexList", MaxReplayStages, listStage);
	for(int iStage = 0 ; iStage < listStage.size(); iStage++)
	{
		int stage = listStage[iStage];
		std::string key = StringUtility::Format("stage%d", stage);

		ref_count_ptr<StageData> data = mapStageData_[stage];
		gstd::RecordBuffer recStage;
		data->WriteRecord(recStage);
		rec.SetRecordAsRecordBuffer(key, recStage);
	}

	if(!rec.WriteToFile(path, "REPLAY"))
	{
		Logger::WriteTop(L"SaveReplay failed: " + path);
		return false;
	}
	userName_.swap(userName);
	return true;
}
ref_count_ptr<ReplayInformation> ReplayInformation::CreateFromFile(std::wstring scriptPath, std::wstring fileName)
{
	std::wstring dir = EPathProperty::GetReplaySaveDirectory(scriptPath);
//	std::string scriptName = PathProperty::GetFileNameWithoutExtension(scriptPath);
//	std::string path = dir + scriptName + StringUtility::Format("_replay%02d.dat", index);
	std::wstring path = dir + fileName;
	
	ref_count_ptr<ReplayInformation> res = CreateFromFile(path);
	return res; 
}
template<class T>
static void ReadReplayList(RecordBuffer& rec, const char* countKey, const char* key, int limit, std::vector<T>& list)
{
	int count;
	if(!rec.GetRecord(countKey, count) || count < 0 || count > limit || !rec.IsExists(key) ||
		rec.GetEntrySize(key) != sizeof(T) * size_t(count))throw wexception(L"Invalid replay list size");
	list.resize(count);
	if(!rec.GetRecord(key, list.data(), static_cast<DWORD>(rec.GetEntrySize(key))))throw wexception(L"Short replay list");
}
static void ReadNested(RecordBuffer& rec, std::string key, RecordBuffer& out)
{
	if(!rec.GetRecordAsRecordBuffer(key, out))throw wexception(L"Invalid replay subrecord: " + StringUtility::ConvertMultiToWide(key));
}
ref_count_ptr<ReplayInformation> ReplayInformation::CreateFromFile(std::wstring path)
try
{
	RecordBuffer rec;
	if(!rec.ReadFromFile(path, "REPLAY"))return NULL;

	int version = rec.GetRecordAsInteger("version");
	if(version != 1)throw wexception(L"Invalid replay version");

	ref_count_ptr<ReplayInformation> res = new ReplayInformation();
	res->path_ = path;
	res->playerScriptID_ = rec.GetRecordAsStringW("playerScriptID");
	res->playerScriptFileName_ = rec.GetRecordAsStringW("playerScriptFileName");
	res->playerScriptReplayName_ = rec.GetRecordAsStringW("playerScriptReplayName");

	res->comment_ = rec.GetRecordAsStringW("comment");
	res->userName_ = rec.GetRecordAsStringW("userName");
	if(!rec.GetRecord("totalScore", res->totalScore_))throw wexception(L"Invalid totalScore");
	res->fpsAvarage_ = rec.GetRecordAsDouble("fpsAvarage");
	if(!rec.GetRecord("date", res->date_))throw wexception(L"Invalid date");
	
	res->userData_->Clear();
	if(rec.IsExists("userData"))
	{
		RecordBuffer recUserData;
		ReadNested(rec, "userData", recUserData);
		res->userData_->ReadRecord(recUserData);
	}

	std::vector<int> listStage;
	ReadReplayList(rec, "stageCount", "stageIndexList", MaxReplayStages, listStage);
	for(int iStage = 0 ; iStage < listStage.size(); iStage++)
	{
		int stage = listStage[iStage];
		std::string key = StringUtility::Format("stage%d", stage);
		ref_count_ptr<StageData> data = new StageData();
		gstd::RecordBuffer recStage;
		if(res->mapStageData_.count(stage))throw wexception(L"Duplicate replay stage");
		ReadNested(rec, key, recStage);
		data->ReadRecord(recStage);
		res->mapStageData_[stage] = data;
	}
	return res;
}
catch(wexception& e){Logger::WriteTop(path + L": " + e.GetMessage());return NULL;}
catch(...){Logger::WriteTop(path + L": replay allocation failure");return NULL;}


//ReplayInformation::StageData
double ReplayInformation::StageData::GetFramePerSecondAvarage()
{
	double res = 0;
	for(int iFrame = 0 ; iFrame < listFramePerSecond_.size(); iFrame++)
	{
		res += listFramePerSecond_[iFrame];
	}

	if(listFramePerSecond_.size() > 0)
		res /= listFramePerSecond_.size();
	return res;
}
std::set<std::string> ReplayInformation::StageData::GetCommonDataAreaList()
{
	std::set<std::string> res;
	std::map<std::string, ref_count_ptr<RecordBuffer> >::iterator itrCommonData;
	for(itrCommonData = mapCommonData_.begin() ; itrCommonData != mapCommonData_.end() ; itrCommonData++)
	{
		std::string key = itrCommonData->first;
		res.insert(key);
	}
	return res;
}
ref_count_ptr<ScriptCommonData> ReplayInformation::StageData::GetCommonData(std::string area)
{
	const auto entry = mapCommonData_.find(area);
	if(entry == mapCommonData_.end())return NULL;

	ref_count_ptr<ScriptCommonData> res = new ScriptCommonData();
	res->ReadRecord(*entry->second);
	return res;
}
void ReplayInformation::StageData::SetCommonData(std::string area, ref_count_ptr<ScriptCommonData> commonData)
{
	ref_count_ptr<RecordBuffer> record = new RecordBuffer();
	if(commonData != NULL)
		commonData->WriteRecord(*record);
	mapCommonData_[area] = record;
}

static void ReadOptionalReplayScore(RecordBuffer& record, const char* key, _int64& score)
{
	// Older files may omit scores. Only check presence if the exact-width read fails.
	if(!record.GetRecord(key, score) && record.IsExists(key))
		throw wexception(L"Invalid replay " + StringUtility::ConvertMultiToWide(key));
}
void ReplayInformation::StageData::ReadRecord(gstd::RecordBuffer& record)
{
	mainScriptID_ = record.GetRecordAsStringW("mainScriptID");
	mainScriptName_ = record.GetRecordAsStringW("mainScriptName");
	mainScriptRelativePath_ = record.GetRecordAsStringW("mainScriptRelativePath");
	ReadOptionalReplayScore(record, "scoreStart", scoreStart_);
	ReadOptionalReplayScore(record, "scoreLast", scoreLast_);
	if(!record.GetRecord("graze", graze_))throw wexception(L"Invalid replay graze");
	if(!record.GetRecord("point", point_))throw wexception(L"Invalid replay point");
	frameEnd_ = record.GetRecordAsInteger("frameEnd");
	randSeed_ = record.GetRecordAsInteger("randSeed");
	ReadNested(record, "recordKey", *recordKey_);
	KeyReplayManager validator(NULL);
	validator.ReadRecord(*recordKey_);
	ReadReplayList(record, "countFramePerSecond", "listFramePerSecond", MaxReplayFpsSamples, listFramePerSecond_);

	//共通データ
	gstd::RecordBuffer recComMap;
	ReadNested(record, "mapCommonData", recComMap);
	std::vector<std::string> listKeyCommonData = recComMap.GetKeyList();
	for(int iCommonData = 0 ; iCommonData < listKeyCommonData.size() ; iCommonData++)
	{
		std::string key = listKeyCommonData[iCommonData];
		ref_count_ptr<RecordBuffer> recComData = new RecordBuffer();
		ReadNested(recComMap, key, *recComData);
		ScriptCommonData check;
		check.ReadRecord(*recComData);
		mapCommonData_[key] = recComData;
	}

	//自機情報
	playerScriptID_ = record.GetRecordAsStringW("playerScriptID");
	playerScriptFileName_ = record.GetRecordAsStringW("playerScriptFileName");
	playerScriptReplayName_ = record.GetRecordAsStringW("playerScriptReplayName");
	playerLife_ = record.GetRecordAsDouble("playerLife");
	playerBombCount_ = record.GetRecordAsDouble("playerBombCount");
	playerPower_ = record.GetRecordAsDouble("playerPower");
	playerRebirthFrame_ = record.GetRecordAsInteger("playerRebirthFrame");
}
void ReplayInformation::StageData::WriteRecord(gstd::RecordBuffer& record)
{
	record.SetRecordAsStringW("mainScriptID", mainScriptID_);
	record.SetRecordAsStringW("mainScriptName", mainScriptName_);
	record.SetRecordAsStringW("mainScriptRelativePath", mainScriptRelativePath_);
	record.SetRecord("scoreStart", scoreStart_);
	record.SetRecord("scoreLast", scoreLast_);
	record.SetRecord("graze", graze_);
	record.SetRecord("point", point_);
	record.SetRecordAsInteger("frameEnd", frameEnd_);
	record.SetRecordAsInteger("randSeed", randSeed_);
	record.SetRecordAsRecordBuffer("recordKey", *recordKey_);

	WriteReplayList(record, "countFramePerSecond", "listFramePerSecond", MaxReplayFpsSamples, listFramePerSecond_);

	//共通データ
	gstd::RecordBuffer recComMap;
	std::map<std::string, ref_count_ptr<RecordBuffer> >::iterator itrCommonData;
	for(itrCommonData = mapCommonData_.begin() ; itrCommonData != mapCommonData_.end() ; itrCommonData++)
	{
		std::string key = itrCommonData->first;
		ref_count_ptr<RecordBuffer> recComData = itrCommonData->second;
		recComMap.SetRecordAsRecordBuffer(key, *recComData);
	}
	record.SetRecordAsRecordBuffer("mapCommonData", recComMap);

	//自機情報
	record.SetRecordAsStringW("playerScriptID", playerScriptID_);
	record.SetRecordAsStringW("playerScriptFileName", playerScriptFileName_);
	record.SetRecordAsStringW("playerScriptReplayName", playerScriptReplayName_);
	record.SetRecordAsDouble("playerLife", playerLife_);
	record.SetRecordAsDouble("playerBombCount", playerBombCount_);
	record.SetRecordAsDouble("playerPower", playerPower_);
	record.SetRecordAsInteger("playerRebirthFrame", playerRebirthFrame_);
}

/**********************************************************
//ReplayInformationManager
**********************************************************/
ReplayInformationManager::ReplayInformationManager()
{

}
ReplayInformationManager::~ReplayInformationManager()
{
}
void ReplayInformationManager::UpdateInformationList(std::wstring pathScript)
{
	mapInfo_.clear();

	std::wstring scriptName = PathProperty::GetFileNameWithoutExtension(pathScript);
	std::wstring fileNameHead = scriptName + L"_replay";
	std::wstring dir = EPathProperty::GetReplaySaveDirectory(pathScript);
	std::vector<std::wstring> listPath = File::GetFilePathList(dir);

	int indexFree = ReplayInformation::INDEX_USER;
	std::vector<std::wstring>::iterator itr;
	for(itr = listPath.begin() ; itr != listPath.end() ; itr++)
	{
		std::wstring path = *itr;
		std::wstring fileName = PathProperty::GetFileName(path);

		if(fileName.compare(0, fileNameHead.size(), fileNameHead) != 0)continue;

		ref_count_ptr<ReplayInformation> info = ReplayInformation::CreateFromFile(pathScript, fileName);
		if(info == NULL)continue;

		std::wstring strKey = fileName.substr(fileNameHead.size());
		strKey = PathProperty::GetFileNameWithoutExtension(strKey);
		int index = StringUtility::ToInteger(strKey);
		if(index > 0)
		{
			strKey = StringUtility::Format(L"%d", index);
		}
		else
		{
			index = indexFree;
			indexFree++;
			strKey = StringUtility::Format(L"%d", index);
		}

		int key = StringUtility::ToInteger(strKey);
		mapInfo_[key] = info;
	}

}
std::vector<int> ReplayInformationManager::GetIndexList()
{
	std::vector<int> res;
	std::map<int, ref_count_ptr<ReplayInformation> >::iterator itr;
	for(itr = mapInfo_.begin() ; itr != mapInfo_.end() ; itr++)
	{
		int key = itr->first;
		res.push_back(key);
	}
	return res;
}
ref_count_ptr<ReplayInformation> ReplayInformationManager::GetInformation(int index)
{
	auto it = mapInfo_.find(index);
	if(it == mapInfo_.end())return NULL;
	return it->second;
}
