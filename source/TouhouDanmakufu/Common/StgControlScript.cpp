#include"StgControlScript.hpp"
#include <array>
#include "../../GcLib/gstd/PlayProfile.hpp"
#include "../../GcLib/gstd/IntegerConversion.hpp"
#include"StgSystem.hpp"

/**********************************************************
//StgControlScriptManager
**********************************************************/
StgControlScriptManager::StgControlScriptManager()
{

}
void StgControlScriptManager::StartController(_int64 id)
{
	// The grant belongs to this VM only, not the script type, path, ID or cache.
	auto script = GetScript(id);
	if(auto* root = dynamic_cast<StgControlScript*>(script.GetPointer()))root->controlsPlay_ = true;
	StartScript(id);
}
StgControlScriptManager::~StgControlScriptManager()
{

}

/**********************************************************
//StgControlScriptInformation
**********************************************************/
StgControlScriptInformation::StgControlScriptInformation()
{
	replayManager_ = new ReplayInformationManager();
}
StgControlScriptInformation::~StgControlScriptInformation()
{
}
void StgControlScriptInformation::LoadFreePlayerList()
{
	std::wstring dir = EPathProperty::GetPlayerScriptRootDirectory();
	listFreePlayer_ = ScriptInformation::FindPlayerScriptInformationList(dir);

	//ソート
	std::sort(listFreePlayer_.begin(), listFreePlayer_.end(), ScriptInformation::PlayerListSort());
}
void StgControlScriptInformation::LoadReplayInformation(std::wstring pathMainScript)
{
	replayManager_->UpdateInformationList(pathMainScript);
}


/**********************************************************
//StgControlScript
**********************************************************/
const function stgControlFunction[] =  
{
	//関数：
	//STG制御共通関数：共通データ
	{"SaveCommonDataAreaA1", StgControlScript::Func_SaveCommonDataAreaA1, 1},
	{"LoadCommonDataAreaA1", StgControlScript::Func_LoadCommonDataAreaA1, 1},
	{"SaveCommonDataAreaA2", StgControlScript::Func_SaveCommonDataAreaA2, 2},
	{"LoadCommonDataAreaA2", StgControlScript::Func_LoadCommonDataAreaA2, 2},

	//STG制御共通関数：キー系
	{"AddVirtualKey", StgControlScript::Func_AddVirtualKey, 3},
	{"AddReplayTargetVirtualKey", StgControlScript::Func_AddReplayTargetVirtualKey, 1},
	{"SetSkipModeKey", StgControlScript::Func_SetSkipModeKey, 1},

	//STG制御共通関数：システム関連
	{"GetScore", StgControlScript::Func_GetScore, 0},
	{"AddScore", StgControlScript::Func_AddScore, 1},
	{"GetGraze", StgControlScript::Func_GetGraze, 0},
	{"AddGraze", StgControlScript::Func_AddGraze, 1},
	{"GetPoint", StgControlScript::Func_GetPoint, 0},
	{"AddPoint", StgControlScript::Func_AddPoint, 1},
	{"IsReplay", StgControlScript::Func_IsReplay, 0},
	{"AddArchiveFile", StgControlScript::Func_AddArchiveFile, 1},
	{"GetCurrentFps", StgControlScript::Func_GetCurrentFps, 0},
	{"GetStageTime", StgControlScript::Func_GetStageTime, 0},
	{"GetStageTimeF", StgControlScript::Func_GetStageTimeF, 0},
	{"GetPackageTime", StgControlScript::Func_GetPackageTime, 0},

	{"GetStgFrameLeft", StgControlScript::Func_GetStgFrameLeft, 0},
	{"GetStgFrameTop", StgControlScript::Func_GetStgFrameTop, 0},
	{"GetStgFrameWidth", StgControlScript::Func_GetStgFrameWidth, 0},
	{"GetStgFrameHeight", StgControlScript::Func_GetStgFrameHeight, 0},

	{"GetMainPackageScriptPath", StgControlScript::Func_GetMainPackageScriptPath, 0},
	{"GetScriptPathList", StgControlScript::Func_GetScriptPathList, 2},
	{"GetScriptInfoA1", StgControlScript::Func_GetScriptInfoA1, 2},

	//STG共通関数：描画関連
	{"ClearInvalidRenderPriority", StgControlScript::Func_ClearInvalidRenderPriority, 0},
	{"SetInvalidRenderPriorityA1", StgControlScript::Func_SetInvalidRenderPriorityA1, 2},
	{"GetReservedRenderTargetName", StgControlScript::Func_GetReservedRenderTargetName, 1},
	{"RenderToTextureA1", StgControlScript::Func_RenderToTextureA1, 4},
	{"RenderToTextureB1", StgControlScript::Func_RenderToTextureB1, 3},
	{"SaveSnapShotA1", StgControlScript::Func_SaveSnapShotA1, 1},
	{"SaveSnapShotA2", StgControlScript::Func_SaveSnapShotA2, 5},

	//STG制御共通関数：自機関連
	{"GetPlayerID", StgControlScript::Func_GetPlayerID, 0},
	{"GetPlayerReplayName", StgControlScript::Func_GetPlayerReplayName, 0},

	//STG制御共通関数：ユーザスクリプト
	{"SetPauseScriptPath", StgControlScript::Func_SetPauseScriptPath, 1},
	{"SetEndSceneScriptPath", StgControlScript::Func_SetEndSceneScriptPath, 1},
	{"SetReplaySaveSceneScriptPath", StgControlScript::Func_SetReplaySaveSceneScriptPath, 1},

	//STG制御共通関数：自機スクリプト
	{"GetLoadFreePlayerScriptList", StgControlScript::Func_GetLoadFreePlayerScriptList, 0},
	{"GetFreePlayerScriptCount", StgControlScript::Func_GetFreePlayerScriptCount, 0},
	{"GetFreePlayerScriptInfo", StgControlScript::Func_GetFreePlayerScriptInfo, 2},

	//STG制御共通関数：リプレイ関連
	{"LoadReplayList", StgControlScript::Func_LoadReplayList, 0},
	{"GetValidReplayIndices", StgControlScript::Func_GetValidReplayIndices, 0},
	{"IsValidReplayIndex", StgControlScript::Func_IsValidReplayIndex, 1},
	{"GetReplayInfo", StgControlScript::Func_GetReplayInfo, 2},
	{"SetReplayInfo", StgControlScript::Func_SetReplayInfo, 2},
	{"GetReplayUserData", StgControlScript::Func_GetReplayUserData, 2},
	{"SetReplayUserData", StgControlScript::Func_SetReplayUserData, 2},
	{"IsReplayUserDataExists", StgControlScript::Func_IsReplayUserDataExists, 2},
	{"SaveReplay", StgControlScript::Func_SaveReplay, 2},

	//定数：
	{"EV_USER_COUNT", constant<StgControlScript::EV_USER_COUNT>::func, 0},
	{"EV_USER", constant<StgControlScript::EV_USER>::func, 0},
	{"EV_USER_SYSTEM", constant<StgControlScript::EV_USER_SYSTEM>::func, 0},
	{"EV_USER_STAGE", constant<StgControlScript::EV_USER_STAGE>::func, 0},
	{"EV_USER_PLAYER", constant<StgControlScript::EV_USER_PLAYER>::func, 0},
	{"EV_USER_PACKAGE", constant<StgControlScript::EV_USER_PACKAGE>::func, 0},

	{"TYPE_SCRIPT_ALL", constant<StgControlScript::TYPE_SCRIPT_ALL>::func, 0},
	{"TYPE_SCRIPT_PLAYER", constant<StgControlScript::TYPE_SCRIPT_PLAYER>::func, 0},
	{"TYPE_SCRIPT_SINGLE", constant<StgControlScript::TYPE_SCRIPT_SINGLE>::func, 0},
	{"TYPE_SCRIPT_PLURAL", constant<StgControlScript::TYPE_SCRIPT_PLURAL>::func, 0},
	{"TYPE_SCRIPT_STAGE", constant<StgControlScript::TYPE_SCRIPT_STAGE>::func, 0},
	{"TYPE_SCRIPT_PACKAGE", constant<StgControlScript::TYPE_SCRIPT_PACKAGE>::func, 0},

	{"INFO_SCRIPT_TYPE", constant<StgControlScript::INFO_SCRIPT_TYPE>::func, 0},
	{"INFO_SCRIPT_PATH", constant<StgControlScript::INFO_SCRIPT_PATH>::func, 0},
	{"INFO_SCRIPT_ID", constant<StgControlScript::INFO_SCRIPT_ID>::func, 0},
	{"INFO_SCRIPT_TITLE", constant<StgControlScript::INFO_SCRIPT_TITLE>::func, 0},
	{"INFO_SCRIPT_TEXT", constant<StgControlScript::INFO_SCRIPT_TEXT>::func, 0},
	{"INFO_SCRIPT_IMAGE", constant<StgControlScript::INFO_SCRIPT_IMAGE>::func, 0},
	{"INFO_SCRIPT_REPLAY_NAME", constant<StgControlScript::INFO_SCRIPT_REPLAY_NAME>::func, 0},

	{"REPLAY_FILE_PATH", constant<StgControlScript::REPLAY_FILE_PATH>::func, 0},
	{"REPLAY_DATE_TIME", constant<StgControlScript::REPLAY_DATE_TIME>::func, 0},
	{"REPLAY_USER_NAME", constant<StgControlScript::REPLAY_USER_NAME>::func, 0},
	{"REPLAY_TOTAL_SCORE", constant<StgControlScript::REPLAY_TOTAL_SCORE>::func, 0},
	{"REPLAY_FPS_AVERAGE", constant<StgControlScript::REPLAY_FPS_AVERAGE>::func, 0},
	{"REPLAY_PLAYER_NAME", constant<StgControlScript::REPLAY_PLAYER_NAME>::func, 0},
	{"REPLAY_STAGE_INDEX_LIST", constant<StgControlScript::REPLAY_STAGE_INDEX_LIST>::func, 0},
	{"REPLAY_STAGE_START_SCORE_LIST", constant<StgControlScript::REPLAY_STAGE_START_SCORE_LIST>::func, 0},
	{"REPLAY_STAGE_LAST_SCORE_LIST", constant<StgControlScript::REPLAY_STAGE_LAST_SCORE_LIST>::func, 0},
	{"REPLAY_COMMENT", constant<StgControlScript::REPLAY_COMMENT>::func, 0},

	{"REPLAY_INDEX_ACTIVE", constant<ReplayInformation::INDEX_ACTIVE>::func, 0},
	{"REPLAY_INDEX_DIGIT_MIN", constant<ReplayInformation::INDEX_DIGIT_MIN>::func, 0},
	{"REPLAY_INDEX_DIGIT_MAX", constant<ReplayInformation::INDEX_DIGIT_MAX>::func, 0},
	{"REPLAY_INDEX_USER", constant<ReplayInformation::INDEX_USER>::func, 0},

	{"RESULT_CANCEL", constant<StgControlScript::RESULT_CANCEL>::func, 0},
	{"RESULT_END", constant<StgControlScript::RESULT_END>::func, 0},
	{"RESULT_RETRY", constant<StgControlScript::RESULT_RETRY>::func, 0},
	{"RESULT_SAVE_REPLAY", constant<StgControlScript::RESULT_SAVE_REPLAY>::func, 0},
};
static constexpr std::array<gstd::function, 2> qualifiedControl = {{
	{"System::GetPlayMode", StgControlScript::Func_GetPlayMode, 0},
	{"System::SetPlayMode", StgControlScript::Func_SetPlayMode, 1},
}};
gstd::value StgControlScript::Func_GetPlayMode(script_machine* machine, int, value const*)
{
	auto* script = static_cast<StgControlScript*>(machine->data);
	if(!script->systemController_ || script->mainThreadID_ != GetCurrentThreadId())
		return script->CreateStringValue(L"unknown");
	return script->CreateStringValue(script->systemController_->GetPlayMode());
}
bool StgControlScript::_ControlsCurrentSession()
{
	if(!controlsPlay_ || IsEndScript() || !systemController_)return false;
	if(auto* package = systemController_->GetPackageController())
		return scriptManager_ == package->GetScriptManager().GetPointer();
	auto* stage = systemController_->GetStageController();
	if(!stage || scriptManager_ != stage->GetScriptManagerP())return false;
	auto main = stage->GetStageInformation()->GetMainScriptInformation();
	// Only the actual Plural entry may receive the built-in driver's grant.
	return main == NULL || main->GetType() != ScriptInformation::TYPE_PLURAL ||
		GetPath() == PathProperty::GetUnique(main->GetScriptPath());
}
gstd::value StgControlScript::Func_SetPlayMode(script_machine* machine, int, value const* argv)
{
	auto* script = static_cast<StgControlScript*>(machine->data);
	const bool accepted = script->mainThreadID_ == GetCurrentThreadId() &&
		script->_ControlsCurrentSession() && machine->in_initialize() &&
		argv[0].has_data() && argv[0].get_type() == machine->get_engine()->get_string_type() &&
		script->systemController_->SetPlayMode(argv[0].as_string());
	return script->CreateBooleanValue(accepted);
}

StgControlScript::StgControlScript(StgSystemController* systemController) : StgControlScript(systemController, ObjectManagerRef())
{
}
StgControlScript::StgControlScript(const ObjectManagerRef& manager) : DnhScript(manager)
{
	systemController_ = NULL;
	scriptManager_ = NULL;
	_AddFunction(stgControlFunction, sizeof(stgControlFunction) / sizeof(function));
	_AddFunction(qualifiedControl.data(), static_cast<int>(qualifiedControl.size()), gstd::BuiltinTable::QualifiedControl);

	bLoad_ = false;
	bEndScript_ = false;
	bAutoDeleteObject_ = false;
}
StgControlScript::StgControlScript(StgSystemController* systemController, const ObjectManagerRef& manager)
	: StgControlScript(manager)
{
	systemController_ = systemController;
	SetScriptEngineCache(systemController->GetScriptEngineCache());
	commonDataManager_ = systemController->GetCommonDataManager();
}


//STG制御共通関数：共通データ
static bool SaveCommonArea(ScriptCommonData& commonData, const std::wstring& pathSave)
{
	PlayProfile::Scope total(PlayProfile::CommonSave);
	File directory(PathProperty::GetFileDirectory(pathSave));
	directory.CreateDirectory();

	RecordBuffer record;
	{
		PlayProfile::Scope encode(PlayProfile::CommonEncode);
		commonData.WriteRecord(record);
	}
	PlayProfile::Scope write(PlayProfile::CommonWrite);
	return record.WriteToFile(pathSave);
}

gstd::value StgControlScript::Func_SaveCommonDataAreaA1(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgControlScript* script = (StgControlScript*)machine->data;
	ref_count_ptr<StgSystemInformation> infoSystem = script->systemController_->GetSystemInformation();

	std::wstring area = argv[0].as_string();
	std::string sArea = to_mbcs(area);
	ScriptCommonDataManager* commonDataManager = script->GetCommonDataManager();
	ref_count_ptr<ScriptCommonData> commonData = commonDataManager->GetData(sArea);
	if(commonData == NULL)
		return value(machine->get_engine()->get_boolean_type(), false);

	std::wstring pathMain = infoSystem->GetMainScriptInformation()->GetScriptPath();
	std::wstring pathSave = EPathProperty::GetCommonDataPath(pathMain, area);
	bool saved = SaveCommonArea(*commonData, pathSave);
	return value(machine->get_engine()->get_boolean_type(), saved);
}

static bool LoadCommonArea(ScriptCommonDataManager* commonDataManager,
	const std::string& area, const std::wstring& pathSave)
{
	PlayProfile::Scope total(PlayProfile::CommonLoad);
	RecordBuffer record;
	{
		PlayProfile::Scope read(PlayProfile::CommonRead);
		if(!record.ReadFromFile(pathSave))
			return false;
	}

	ref_count_ptr<ScriptCommonData> commonData = new ScriptCommonData();
	try{
		PlayProfile::Scope decode(PlayProfile::CommonDecode);
		commonData->ReadRecord(record);
	}
	catch(...){
		Logger::WriteTop(pathSave + L": invalid common data");
		return false;
	}
	// Replace the area only after every entry has been decoded.
	PlayProfile::Scope replace(PlayProfile::CommonReplace);
	commonDataManager->SetData(area, commonData);

	return true;
}

gstd::value StgControlScript::Func_LoadCommonDataAreaA1(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgControlScript* script = (StgControlScript*)machine->data;
	ref_count_ptr<StgSystemInformation> infoSystem = script->systemController_->GetSystemInformation();

	std::wstring area = argv[0].as_string();
	std::string sArea = to_mbcs(area);
	ScriptCommonDataManager* commonDataManager = script->GetCommonDataManager();
	
	std::wstring pathMain = infoSystem->GetMainScriptInformation()->GetScriptPath();
	std::wstring pathSave = EPathProperty::GetCommonDataPath(pathMain, area);
	bool loaded = LoadCommonArea(commonDataManager, sArea, pathSave);
	return value(machine->get_engine()->get_boolean_type(), loaded);
}

gstd::value StgControlScript::Func_SaveCommonDataAreaA2(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgControlScript* script = (StgControlScript*)machine->data;
	ref_count_ptr<StgSystemInformation> infoSystem = script->systemController_->GetSystemInformation();

	std::string area = to_mbcs(argv[0].as_string());
	ScriptCommonDataManager* commonDataManager = script->GetCommonDataManager();
	ref_count_ptr<ScriptCommonData> commonData = commonDataManager->GetData(area);
	if(commonData == NULL)
		return value(machine->get_engine()->get_boolean_type(), false);

	std::wstring pathSave = argv[1].as_string();
	bool saved = SaveCommonArea(*commonData, pathSave);
	return value(machine->get_engine()->get_boolean_type(), saved);
}
gstd::value StgControlScript::Func_LoadCommonDataAreaA2(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgControlScript* script = (StgControlScript*)machine->data;
	ref_count_ptr<StgSystemInformation> infoSystem = script->systemController_->GetSystemInformation();

	std::string area = to_mbcs(argv[0].as_string());
	ScriptCommonDataManager* commonDataManager = script->GetCommonDataManager();
	
	std::wstring pathSave = argv[1].as_string();
	bool loaded = LoadCommonArea(commonDataManager, area, pathSave);
	return value(machine->get_engine()->get_boolean_type(), loaded);
}

//STG制御共通関数：キー系
gstd::value StgControlScript::Func_AddVirtualKey(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	EDirectInput* input = EDirectInput::GetInstance();
	int padIndex = input->GetPadIndex();
	
	int id;
	if(!gstd::TryInt32(argv[0].as_real(), id))
		throw gstd::wexception(L"AddVirtualKey: expected a signed 32-bit number");
	int key;
	if(!gstd::TryInt32(argv[1].as_real(), key))return value();
	int padButton;
	if(!gstd::TryInt32(argv[2].as_real(), padButton))return value();

	ref_count_ptr<VirtualKey> vkey = new VirtualKey(key, padIndex, padButton);
	input->AddKeyMap(id, vkey);

	return value();
}
gstd::value StgControlScript::Func_AddReplayTargetVirtualKey(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgControlScript* script = (StgControlScript*)machine->data;
	ref_count_ptr<StgSystemInformation> infoSystem = script->systemController_->GetSystemInformation();
	StgStageController* stageController = script->systemController_->GetStageController();

	int id;
	if(!gstd::TryInt32(argv[0].as_real(), id))
		throw gstd::wexception(L"AddReplayTargetVirtualKey: expected a signed 32-bit number");
	infoSystem->AddReplayTargetKey(id);
	if(stageController != NULL)
	{
		ref_count_ptr<KeyReplayManager> keyReplayManager = stageController->GetKeyReplayManager();
		if(keyReplayManager != NULL)keyReplayManager->AddTarget(id);
	}

	return value();
}
gstd::value StgControlScript::Func_SetSkipModeKey(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	int id;
	if(!gstd::TryInt32(argv[0].as_real(), id))
		throw gstd::wexception(L"SetSkipModeKey: expected a signed 32-bit number");
	EFpsController* fpsController = EFpsController::GetInstance();
	fpsController->SetFastModeKey(id);

	return value();
}

//STG制御共通関数：システム関連
static ref_count_ptr<StgStageInformation> CurrentStageInfo(StgSystemController* system)
{
	auto* stage = system->GetStageController();
	if(stage == NULL)return NULL;
	return stage->GetStageInformation();
}

gstd::value StgControlScript::Func_GetScore(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgControlScript* script = (StgControlScript*)machine->data;
	auto info = CurrentStageInfo(script->systemController_);
	long double res = info != NULL ? info->GetScore() : 0;
	return value(machine->get_engine()->get_real_type(), res);
}
gstd::value StgControlScript::Func_AddScore(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgControlScript* script = (StgControlScript*)machine->data;
	auto info = CurrentStageInfo(script->systemController_);
	if(info == NULL)return value();

	const _int64 inc = gstd::ClampInt64(argv[0].as_real());
	info->AddScore(inc);
	return value();
}
gstd::value StgControlScript::Func_GetGraze(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgControlScript* script = (StgControlScript*)machine->data;
	auto info = CurrentStageInfo(script->systemController_);
	long double res = info != NULL ? info->GetGraze() : 0;
	return value(machine->get_engine()->get_real_type(), res);
}
gstd::value StgControlScript::Func_AddGraze(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgControlScript* script = (StgControlScript*)machine->data;
	auto info = CurrentStageInfo(script->systemController_);
	if(info == NULL)return value();

	const _int64 inc = gstd::ClampInt64(argv[0].as_real());
	info->AddGraze(inc);
	return value();
}
gstd::value StgControlScript::Func_GetPoint(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgControlScript* script = (StgControlScript*)machine->data;
	auto info = CurrentStageInfo(script->systemController_);
	long double res = info != NULL ? info->GetPoint() : 0;
	return value(machine->get_engine()->get_real_type(), res);
}
gstd::value StgControlScript::Func_AddPoint(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgControlScript* script = (StgControlScript*)machine->data;
	auto info = CurrentStageInfo(script->systemController_);
	if(info == NULL)return value();

	const _int64 inc = gstd::ClampInt64(argv[0].as_real());
	info->AddPoint(inc);
	return value();
}
gstd::value StgControlScript::Func_IsReplay(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgControlScript* script = (StgControlScript*)machine->data;
	auto info = CurrentStageInfo(script->systemController_);
	bool res = info != NULL && info->IsReplay();
	return value(machine->get_engine()->get_boolean_type(), res);
}
gstd::value StgControlScript::Func_AddArchiveFile(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	FileManager* fileManager = FileManager::GetBase();

	std::wstring path = argv[0].as_string();
	bool res = fileManager->AddArchiveFile(path);
	return value(machine->get_engine()->get_boolean_type(), res);
}
gstd::value StgControlScript::Func_GetCurrentFps(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	EFpsController* fpsController = EFpsController::GetInstance();
	long double res = fpsController->GetCurrentWorkFps();
	return value(machine->get_engine()->get_real_type(), res);
}
gstd::value StgControlScript::Func_GetStageTime(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgControlScript* script = (StgControlScript*)machine->data;
	auto info = CurrentStageInfo(script->systemController_);
	long double res = info != NULL ? info->GetStageElapsedTime(timeGetTime()) : 0;
	return value(machine->get_engine()->get_real_type(), res);
}
gstd::value StgControlScript::Func_GetStageTimeF(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgControlScript* script = (StgControlScript*)machine->data;
	auto info = CurrentStageInfo(script->systemController_);
	long double res = info != NULL ? info->GetCurrentFrame() : 0;
	return value(machine->get_engine()->get_real_type(), res);
}
gstd::value StgControlScript::Func_GetPackageTime(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgControlScript* script = (StgControlScript*)machine->data;
	auto* package = script->systemController_->GetPackageController();
	ref_count_ptr<StgPackageInformation> info;
	if(package != NULL)info = package->GetPackageInformation();
	long double res = info != NULL ? info->GetPackageElapsedTime(timeGetTime()) : 0;
	return value(machine->get_engine()->get_real_type(), res);
}

gstd::value StgControlScript::Func_GetStgFrameLeft(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgControlScript* script = (StgControlScript*)machine->data;
	auto info = CurrentStageInfo(script->systemController_);
	const RECT rect = info != NULL ? info->GetStgFrameRect() : RECT{};
	long double res = rect.left;
	return value(machine->get_engine()->get_real_type(), res);
}
gstd::value StgControlScript::Func_GetStgFrameTop(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgControlScript* script = (StgControlScript*)machine->data;
	auto info = CurrentStageInfo(script->systemController_);
	const RECT rect = info != NULL ? info->GetStgFrameRect() : RECT{};
	long double res = rect.top;
	return value(machine->get_engine()->get_real_type(), res);
}	
gstd::value StgControlScript::Func_GetStgFrameWidth(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgControlScript* script = (StgControlScript*)machine->data;
	auto info = CurrentStageInfo(script->systemController_);
	const RECT rect = info != NULL ? info->GetStgFrameRect() : RECT{};
	long double res = rect.right - rect.left;
	return value(machine->get_engine()->get_real_type(), res);
}
gstd::value StgControlScript::Func_GetStgFrameHeight(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgControlScript* script = (StgControlScript*)machine->data;
	auto info = CurrentStageInfo(script->systemController_);
	const RECT rect = info != NULL ? info->GetStgFrameRect() : RECT{};
	long double res = rect.bottom - rect.top;
	return value(machine->get_engine()->get_real_type(), res);
}
gstd::value StgControlScript::Func_GetMainPackageScriptPath(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgControlScript* script = (StgControlScript*)machine->data;
	StgPackageController* packageController = script->systemController_->GetPackageController();

	std::wstring path = L"";
	if(packageController != NULL)
	{
		ref_count_ptr<ScriptInformation> infoScript = 
			packageController->GetPackageInformation()->GetMainScriptInformation();
		path = infoScript->GetScriptPath();
	}

	std::wstring res = path;
	return value(machine->get_engine()->get_string_type(), res);
}
gstd::value StgControlScript::Func_GetScriptPathList(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgControlScript* script = (StgControlScript*)machine->data;

	std::vector<std::wstring> listRes;
	std::wstring dir = argv[0].as_string();
	dir = PathProperty::GetFileDirectory(dir);

	int typeScript;
	if(!gstd::TryInt32(argv[1].as_real(), typeScript))return script->CreateStringArrayValue(listRes);
	std::vector<std::wstring> listFile = File::GetFilePathList(dir);
	for(int iFile = 0 ; iFile < listFile.size() ; iFile++)
	{
		std::wstring path = listFile[iFile];

		//明らかに関係なさそうな拡張子は除外
		std::wstring ext = PathProperty::GetFileExtension(path);
		if(ScriptInformation::IsExcludeExtention(ext))continue;

		path = PathProperty::GetUnique(path);
		ref_count_ptr<ScriptInformation> infoScript = ScriptInformation::CreateScriptInformation(path, true);
		if(infoScript == NULL)continue;
		if(typeScript != TYPE_SCRIPT_ALL && typeScript != infoScript->GetType())continue;

		script->mapScriptInfo_[path] = infoScript;
		listRes.push_back(path);
	}

	gstd::value res = script->CreateStringArrayValue(listRes);
	return res;
}
gstd::value StgControlScript::Func_GetScriptInfoA1(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgControlScript* script = (StgControlScript*)machine->data;

	std::wstring path = argv[0].as_string();
	int type;
	if(!gstd::TryInt32(argv[1].as_real(), type))
		throw gstd::wexception(L"GetScriptInfoA1: invalid selector");

	ref_count_ptr<ScriptInformation> infoScript = NULL;
	if(script->mapScriptInfo_.find(path) != script->mapScriptInfo_.end())
		infoScript = script->mapScriptInfo_[path];
	else
	{
		infoScript = ScriptInformation::CreateScriptInformation(path, true);
		script->mapScriptInfo_[path] = infoScript;
	}
	if(infoScript == NULL)
		throw gstd::wexception(ErrorUtility::GetFileNotFoundErrorMessage(path));

	value res;
	switch(type)
	{
		case INFO_SCRIPT_TYPE:
			res = script->CreateRealValue(infoScript->GetType());
			break;
		case INFO_SCRIPT_PATH:
			res = script->CreateStringValue(infoScript->GetScriptPath());
			break;
		case INFO_SCRIPT_ID:
			res = script->CreateStringValue(infoScript->GetID());
			break;
		case INFO_SCRIPT_TITLE:
			res = script->CreateStringValue(infoScript->GetTitle());
			break;
		case INFO_SCRIPT_TEXT:
			res = script->CreateStringValue(infoScript->GetText());
			break;
		case INFO_SCRIPT_IMAGE:
			res = script->CreateStringValue(infoScript->GetImagePath());
			break;
		case INFO_SCRIPT_REPLAY_NAME:
			res = script->CreateStringValue(infoScript->GetReplayName());
			break;
	}

	return res;
}

//STG共通関数：描画関連
// Exclusion ranges allow -1 as a sentinel. Drawing starts at priority zero.
static bool ReadPriorityRange(StgControlScript* script, const value& first, const value& last,
	int firstMinimum, int& low, int& high)
{
	if(!gstd::TryInt32(first.as_real(), low) || !gstd::TryInt32(last.as_real(), high))return false;
	const int capacity = script->GetObjectManager()->GetRenderBucketCapacity();
	const int upper = capacity == INT_MAX ? INT_MAX : capacity + 1;
	low = max(firstMinimum, min(low, upper));
	high = max(-1, min(high, capacity));
	return true;
}

gstd::value StgControlScript::Func_ClearInvalidRenderPriority(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgControlScript* script = (StgControlScript*)machine->data;
	StgSystemController* systemController = script->systemController_;
	ref_count_ptr<StgSystemInformation> infoSystem = systemController->GetSystemInformation();
	infoSystem->SetInvaridRenderPriority(-1, -1);

	return value();
}
gstd::value StgControlScript::Func_SetInvalidRenderPriorityA1(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgControlScript* script = (StgControlScript*)machine->data;
	StgSystemController* systemController = script->systemController_;
	ref_count_ptr<StgSystemInformation> infoSystem = systemController->GetSystemInformation();

	int priMin, priMax;
	if(!ReadPriorityRange(script, argv[0], argv[1], -1, priMin, priMax))return value();
	infoSystem->SetInvaridRenderPriority(priMin, priMax);

	return value();
}

gstd::value StgControlScript::Func_GetReservedRenderTargetName(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgControlScript* script = (StgControlScript*)machine->data;

	int index;
	if(!gstd::TryInt32(argv[0].as_real(), index))
		throw gstd::wexception(L"GetReservedRenderTargetName: expected a signed 32-bit number");
	ETextureManager* textureManager = ETextureManager::GetInstance();
	std::wstring name = textureManager->GetReservedRenderTargetName(index);

	return value(machine->get_engine()->get_string_type(), name);
}
gstd::value StgControlScript::Func_RenderToTextureA1(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgControlScript* script = (StgControlScript*)machine->data;
	ETextureManager* textureManager = ETextureManager::GetInstance();
	StgSystemController* systemController = script->systemController_;

	std::wstring name = argv[0].as_string();
	int priMin, priMax;
	if(!ReadPriorityRange(script, argv[1], argv[2], 0, priMin, priMax))return value();
	bool bClear = argv[3].as_boolean();

	DirectGraphics* graphics = DirectGraphics::GetBase();
	auto texture = script->_FindRenderTarget(name);
	if(texture == NULL && textureManager->IsDataExists(name))
	{
		texture = new Texture();
		texture->CreateRenderTarget(name);
	}

	if(texture == NULL || !graphics->SetRenderTarget(texture))return value();
	if(!graphics->BeginScene(bClear))return value();

	systemController->RenderScriptObject(priMin, priMax);

	graphics->EndScene();
	graphics->SetRenderTarget(NULL);
/*
	{
		static int count = 0;
		std::string path = StringUtility::Format("temp_%04d.bmp", count);
		RECT rect = {0, 0, 640, 480};
		IDirect3DSurface9* pBackSurface = texture->GetD3DSurface();
		D3DXSaveSurfaceToFile(path.c_str(), D3DXIFF_BMP, 
								pBackSurface, NULL, &rect );
		count++;
	}
*/
	return value();
}
gstd::value StgControlScript::Func_RenderToTextureB1(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgControlScript* script = (StgControlScript*)machine->data;
	ETextureManager* textureManager = ETextureManager::GetInstance();

	std::wstring name = argv[0].as_string();
	int id = gstd::ScriptIndex(argv[1].as_real());
	bool bClear = argv[2].as_boolean();

	DxScriptRenderObject* obj = dynamic_cast<DxScriptRenderObject*>(script->GetObjectPointer(id));
	if(obj == NULL)return value();

	DirectGraphics* graphics = DirectGraphics::GetBase();
	auto texture = script->_FindRenderTarget(name);

	if(texture == NULL && textureManager->IsDataExists(name))
	{
		texture = new Texture();
		texture->CreateRenderTarget(name);
	}

	if(texture == NULL || !graphics->SetRenderTarget(texture))return value();
	if(!graphics->BeginScene(bClear))return value();

	obj->Render();

	graphics->EndScene();
	graphics->SetRenderTarget(NULL);

	return value();
}

static ref_count_ptr<Texture> CaptureSnapshot(StgSystemController* system)
{
	auto texture = ETextureManager::GetInstance()->GetTexture(TextureManager::TARGET_TRANSITION);
	auto* graphics = DirectGraphics::GetBase();
	if(texture == NULL || !graphics->SetRenderTarget(texture))return NULL;
	if(!graphics->BeginScene(true))return NULL;
	system->RenderScriptObject(0, 100);
	graphics->EndScene();
	if(!graphics->SetRenderTarget(NULL))return NULL;
	return texture;
}

gstd::value StgControlScript::Func_SaveSnapShotA1(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgControlScript* script = (StgControlScript*)machine->data;
	std::wstring path = argv[0].as_string();
	_SaveRenderTarget(CaptureSnapshot(script->systemController_), path, NULL);
	return value();
}
gstd::value StgControlScript::Func_SaveSnapShotA2(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgControlScript* script = (StgControlScript*)machine->data;
	std::wstring path = argv[0].as_string();
	int rcLeft, rcTop, rcRight, rcBottom;
	if(!gstd::TryInt32(argv[1].as_real(), rcLeft) ||
		!gstd::TryInt32(argv[2].as_real(), rcTop) ||
		!gstd::TryInt32(argv[3].as_real(), rcRight) ||
		!gstd::TryInt32(argv[4].as_real(), rcBottom))return value();

	RECT rect = {rcLeft, rcTop, rcRight, rcBottom};
	_SaveRenderTarget(CaptureSnapshot(script->systemController_), path, &rect);
	return value();
}

//STG制御共通関数：自機関連
static ref_count_ptr<ScriptInformation> CurrentPlayerInfo(StgSystemController* system)
{
	auto info = CurrentStageInfo(system);
	if(info == NULL)return NULL;
	return info->GetPlayerScriptInformation();
}

gstd::value StgControlScript::Func_GetPlayerID(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgControlScript* script = (StgControlScript*)machine->data;
	auto player = CurrentPlayerInfo(script->systemController_);
	return value(machine->get_engine()->get_string_type(), player != NULL ? player->GetID() : std::wstring());
}
gstd::value StgControlScript::Func_GetPlayerReplayName(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgControlScript* script = (StgControlScript*)machine->data;
	auto player = CurrentPlayerInfo(script->systemController_);
	return value(machine->get_engine()->get_string_type(), player != NULL ? player->GetReplayName() : std::wstring());
}


//STG制御共通関数：ユーザスクリプト
gstd::value StgControlScript::Func_SetPauseScriptPath(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgControlScript* script = (StgControlScript*)machine->data;
	ref_count_ptr<StgSystemInformation> info = script->systemController_->GetSystemInformation();

	std::wstring path = argv[0].as_string();
	info->SetPauseScriptPath(path);

	return value();
}
gstd::value StgControlScript::Func_SetEndSceneScriptPath(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgControlScript* script = (StgControlScript*)machine->data;
	ref_count_ptr<StgSystemInformation> info = script->systemController_->GetSystemInformation();

	std::wstring path = argv[0].as_string();
	info->SetEndSceneScriptPath(path);

	return value();
}
gstd::value StgControlScript::Func_SetReplaySaveSceneScriptPath(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgControlScript* script = (StgControlScript*)machine->data;
	ref_count_ptr<StgSystemInformation> info = script->systemController_->GetSystemInformation();

	std::wstring path = argv[0].as_string();
	info->SetReplaySaveSceneScriptPath(path);

	return value();
}

//STG制御共通関数：自機スクリプト
gstd::value StgControlScript::Func_GetLoadFreePlayerScriptList(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgControlScript* script = (StgControlScript*)machine->data;
	ref_count_ptr<StgControlScriptInformation> infoControlScript = script->systemController_->GetControlScriptInformation();

	infoControlScript->LoadFreePlayerList();
	const auto& listFreePlayer = infoControlScript->GetFreePlayerList();
	const size_t res = listFreePlayer.size();
	return value(machine->get_engine()->get_real_type(), (long double)res);
}
gstd::value StgControlScript::Func_GetFreePlayerScriptCount(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgControlScript* script = (StgControlScript*)machine->data;
	ref_count_ptr<StgControlScriptInformation> infoControlScript = script->systemController_->GetControlScriptInformation();
	const auto& listFreePlayer = infoControlScript->GetFreePlayerList();

	const size_t res = listFreePlayer.size();
	return value(machine->get_engine()->get_real_type(), (long double)res);
}
gstd::value StgControlScript::Func_GetFreePlayerScriptInfo(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgControlScript* script = (StgControlScript*)machine->data;
	ref_count_ptr<StgControlScriptInformation> infoControlScript = script->systemController_->GetControlScriptInformation();
	const auto& listFreePlayer = infoControlScript->GetFreePlayerList();

	int index = gstd::ScriptIndex(argv[0].as_real());
	int type;
	if(!gstd::TryInt32(argv[1].as_real(), type))
		throw gstd::wexception(L"GetFreePlayerScriptInfo: invalid selector");
	if(index < 0 || index >= listFreePlayer.size())
		script->RaiseError(ErrorUtility::GetErrorMessage(ErrorUtility::ERROR_OUTOFRANGE_INDEX));

	ref_count_ptr<ScriptInformation> infoPlayer = listFreePlayer[index];
	value res;
	switch(type)
	{
		case INFO_SCRIPT_PATH:
			res = script->CreateStringValue(infoPlayer->GetScriptPath());
			break;
		case INFO_SCRIPT_ID:
			res = script->CreateStringValue(infoPlayer->GetID());
			break;
		case INFO_SCRIPT_TITLE:
			res = script->CreateStringValue(infoPlayer->GetTitle());
			break;
		case INFO_SCRIPT_TEXT:
			res = script->CreateStringValue(infoPlayer->GetText());
			break;
		case INFO_SCRIPT_IMAGE:
			res = script->CreateStringValue(infoPlayer->GetImagePath());
			break;
		case INFO_SCRIPT_REPLAY_NAME:
			res = script->CreateStringValue(infoPlayer->GetReplayName());
			break;
	}

	return res;
}

//STG制御共通関数：リプレイ関連
gstd::value StgControlScript::Func_LoadReplayList(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgControlScript* script = (StgControlScript*)machine->data;
	ref_count_ptr<StgControlScriptInformation> infoControlScript = script->systemController_->GetControlScriptInformation();
	ref_count_ptr<StgSystemInformation> infoSystem = script->systemController_->GetSystemInformation();

	std::wstring pathMainScript = infoSystem->GetMainScriptInformation()->GetScriptPath();
	infoControlScript->LoadReplayInformation(pathMainScript);
	return gstd::value();
}
gstd::value StgControlScript::Func_GetValidReplayIndices(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgControlScript* script = (StgControlScript*)machine->data;
	ref_count_ptr<StgControlScriptInformation> infoControlScript = script->systemController_->GetControlScriptInformation();
	ref_count_ptr<ReplayInformationManager> replayInfoManager = infoControlScript->GetReplayInformationManager();

	std::vector<int> listValidIndices = replayInfoManager->GetIndexList();
	std::vector<long double> list;
	for(int iList = 0 ; iList < listValidIndices.size(); iList++)
		list.push_back(listValidIndices[iList]);
		
	gstd::value res = script->CreateRealArrayValue(list);
	return res;
}
gstd::value StgControlScript::Func_IsValidReplayIndex(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgControlScript* script = (StgControlScript*)machine->data;
	ref_count_ptr<StgControlScriptInformation> infoControlScript = script->systemController_->GetControlScriptInformation();
	ref_count_ptr<ReplayInformationManager> replayInfoManager = infoControlScript->GetReplayInformationManager();

	int index = gstd::ScriptIndex(argv[0].as_real());
	bool res = replayInfoManager->GetInformation(index) != NULL;
	return value(machine->get_engine()->get_boolean_type(), res);
}

// IsValidReplayIndex checks saved slots only. These reads also accept the active replay.
static ref_count_ptr<ReplayInformation> RequireReplay(StgControlScript* script,
	StgSystemController* system, int index)
{
	auto replay = index == ReplayInformation::INDEX_ACTIVE
		? system->GetSystemInformation()->GetActiveReplayInformation()
		: system->GetControlScriptInformation()->GetReplayInformationManager()->GetInformation(index);
	if(replay == NULL)
		script->RaiseError(ErrorUtility::GetErrorMessage(ErrorUtility::ERROR_OUTOFRANGE_INDEX));
	return replay;
}

gstd::value StgControlScript::Func_GetReplayInfo(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgControlScript* script = (StgControlScript*)machine->data;

	int index = gstd::ScriptIndex(argv[0].as_real());
	int type;
	if(!gstd::TryInt32(argv[1].as_real(), type))
		throw gstd::wexception(L"GetReplayInfo: invalid selector");

	auto replayInfo = RequireReplay(script, script->systemController_, index);

	value res;
	switch(type)
	{
		case REPLAY_FILE_PATH:
			res = script->CreateStringValue(replayInfo->GetPath());
			break;
		case REPLAY_DATE_TIME:
			res = script->CreateStringValue(replayInfo->GetDateAsString());
			break;
		case REPLAY_USER_NAME:
			res = script->CreateStringValue(replayInfo->GetUserName());
			break;
		case REPLAY_TOTAL_SCORE:
			res = script->CreateRealValue(replayInfo->GetTotalScore());
			break;
		case REPLAY_FPS_AVERAGE:
			res = script->CreateRealValue(replayInfo->GetAvarageFps());
			break;
		case REPLAY_PLAYER_NAME:
			res = script->CreateStringValue(replayInfo->GetPlayerScriptReplayName());
			break;
		case REPLAY_STAGE_INDEX_LIST:
		case REPLAY_STAGE_START_SCORE_LIST:
		case REPLAY_STAGE_LAST_SCORE_LIST:
		{
			const auto stages = replayInfo->GetStageIndexList();
			std::vector<long double> values;
			values.reserve(stages.size());
			for(int stage : stages)
			{
				if(type == REPLAY_STAGE_INDEX_LIST)
					values.push_back(stage);
				else
				{
					auto data = replayInfo->GetStageData(stage);
					values.push_back(type == REPLAY_STAGE_START_SCORE_LIST ?
						data->GetStartScore() : data->GetLastScore());
				}
			}
			res = script->CreateRealArrayValue(values);
			break;
		}
		case REPLAY_COMMENT:
			res = script->CreateStringValue(replayInfo->GetComment());
			break;
	}

	return res;
}
gstd::value StgControlScript::Func_SetReplayInfo(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgControlScript* script = (StgControlScript*)machine->data;
	ref_count_ptr<ReplayInformation> replayInfo = script->systemController_->GetSystemInformation()->GetActiveReplayInformation();
	if(replayInfo == NULL)
		script->RaiseError(L"save target replay not found");

	int type;
	if(!gstd::TryInt32(argv[0].as_real(), type))return value();

	switch(type)
	{
		case REPLAY_COMMENT:
			replayInfo->SetComment(argv[1].as_string());
			break;
	}
	return value();
}
gstd::value StgControlScript::Func_GetReplayUserData(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgControlScript* script = (StgControlScript*)machine->data;

	int index = gstd::ScriptIndex(argv[0].as_real());
	std::string key = to_mbcs(argv[1].as_string());

	auto replayInfo = RequireReplay(script, script->systemController_, index);

	gstd::value res = replayInfo->GetUserData(key);
	return res;
}
gstd::value StgControlScript::Func_SetReplayUserData(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgControlScript* script = (StgControlScript*)machine->data;
	ref_count_ptr<ReplayInformation> replayInfo = script->systemController_->GetSystemInformation()->GetActiveReplayInformation();
	if(replayInfo == NULL)
		script->RaiseError(L"save target replay not found");

	std::string key = to_mbcs(argv[0].as_string());
	gstd::value val = argv[1];
	replayInfo->SetUserData(key, val);
	return value();
}
gstd::value StgControlScript::Func_IsReplayUserDataExists(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgControlScript* script = (StgControlScript*)machine->data;

	int index = gstd::ScriptIndex(argv[0].as_real());
	std::string key = to_mbcs(argv[1].as_string());

	auto replayInfo = RequireReplay(script, script->systemController_, index);

	bool res = replayInfo->IsUserDataExists(key);
	return value(machine->get_engine()->get_boolean_type(), res);
}

gstd::value StgControlScript::Func_SaveReplay(gstd::script_machine* machine, int argc, gstd::value const * argv)
{
	StgControlScript* script = (StgControlScript*)machine->data;
	ref_count_ptr<StgSystemInformation> infoSystem = script->systemController_->GetSystemInformation();
	ref_count_ptr<ScriptInformation> infoMain = script->systemController_->GetSystemInformation()->GetMainScriptInformation();

	ref_count_ptr<ReplayInformation> replayInfoActive = infoSystem->GetActiveReplayInformation();
	if(replayInfoActive == NULL)
		script->RaiseError(L"replay information not found");

	int index = gstd::ScriptIndex(argv[0].as_real());
	if(index <= 0) 
		script->RaiseError(L"replay index error");

	const bool res = replayInfoActive->SaveToFile(infoMain->GetScriptPath(), index, argv[1].as_string());
	return value(machine->get_engine()->get_boolean_type(), res);
}


/**********************************************************
//ScriptInfoPanel
**********************************************************/
ScriptInfoPanel::ScriptInfoPanel()
{
}
bool ScriptInfoPanel::_AddedLogger(HWND hTab)
{
	Create(hTab);
	buttonTerminateScript_.Create(hWnd_);
	buttonTerminateScript_.SetText(L"Terminate(強制終了)");

	LocateParts();
	return true;
}
void ScriptInfoPanel::LocateParts()
{
	int wx = GetClientX();
	int wy = GetClientY();
	int wWidth = GetClientWidth();
	int wHeight = GetClientHeight();

	buttonTerminateScript_.SetBounds(wx + 16, wy + 16, 160, 32);
}
LRESULT ScriptInfoPanel::_WindowProcedure(HWND hWnd,UINT uMsg,WPARAM wParam,LPARAM lParam)
{
	switch (uMsg)
	{
		case WM_COMMAND:
		{
			int id = wParam & 0xffff;
			if(id == buttonTerminateScript_.GetWindowId())
			{
				_TerminateScriptAll();
				return FALSE;
			}
		}
	}
	return _CallPreviousWindowProcedure(hWnd, uMsg, wParam, lParam);
}

void ScriptInfoPanel::_TerminateScriptAll()
{
	ETaskManager* taskManager = ETaskManager::GetInstance();
	std::list<ref_count_ptr<TaskBase> > listTask = taskManager->GetTaskList();
	std::list<ref_count_ptr<TaskBase> >::iterator itr = listTask.begin();
	for(; itr != listTask.end() ; itr++)
	{
		ref_count_ptr<StgSystemController> systemController = 
			ref_count_ptr<StgSystemController>::DownCast(*itr);
		if(systemController != NULL)
		{
			systemController->TerminateScriptAll();
		}
	}
}
