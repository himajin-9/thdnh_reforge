#include"System.hpp"
#include "../../GcLib/gstd/EditorRun.hpp"
#include "../../GcLib/gstd/StartupLog.hpp"
#include"TitleScene.hpp"
#include"ScriptSelectScene.hpp"
#include"StgScene.hpp"

/**********************************************************
//SystemController
**********************************************************/
SystemController::SystemController()
{
	sceneManager_ = new SceneManager();
	transitionManager_ = new TransitionManager();
	infoSystem_ = new SystemInformation();

	//常駐タスク登録
	ETaskManager* taskManager = ETaskManager::GetInstance();
	ref_count_ptr<SystemResidentTask> task = new SystemResidentTask();
	taskManager->AddTask(task);
	taskManager->AddRenderFunction(TTaskFunction<SystemResidentTask>::Create(
		task, &SystemResidentTask::RenderFps), SystemResidentTask::TASK_PRI_RENDER_FPS);
}
SystemController::~SystemController()
{
	transitionManager_ = NULL;
	sceneManager_ = NULL;
}
static bool HasArchiveHeader(const std::wstring& path)
{
	File file(path);
	if(HEADER_ARCHIVEFILE.empty() || HEADER_ARCHIVEFILE.size() > MAXDWORD)return false;
	std::string magic(HEADER_ARCHIVEFILE.size(), 0);
	return file.Open() && file.Read(&magic[0], static_cast<DWORD>(magic.size())) == magic.size()
		&& magic == HEADER_ARCHIVEFILE;
}

// th_dnh.def starts before any archive has been registered. Prefer a
// loose script. Only resolve a missing virtual path by exact archive path.
static ref_count_ptr<ScriptInformation> FindPackageMain(std::wstring path)
{
	if(File::IsExists(path))
	{
		if(!HasArchiveHeader(path))return ScriptInformation::CreateScriptInformation(path, false);

		ref_count_ptr<ScriptInformation> found;
		for(auto info : ScriptInformation::CreateScriptInformationList(path, true))
		{
			if(info->GetType() != ScriptInformation::TYPE_PACKAGE)continue;
			if(found != NULL){
				Logger::WriteTop(path + L": multiple package scripts, specify the internal path");
				return NULL;
			}
			found = info;
		}
		return found;
	}

	const std::wstring root = PathProperty::GetUnique(PathProperty::GetModuleDirectory());
	path = PathProperty::GetUnique(path);
	if(path.compare(0, root.size(), root) != 0)return NULL;
	const std::wstring name = PathProperty::GetFileName(path);
	std::wstring match;
	std::wstring dir = PathProperty::GetFileDirectory(path);
	while(dir.size() >= root.size() && !dir.empty())
	{
		if(File::IsExists(dir))
		{
			for(const auto& candidate : File::GetFilePathList(dir))
			{
				if(_wcsicmp(PathProperty::GetFileExtension(candidate).c_str(), L".dat"))continue;
				if(!HasArchiveHeader(candidate))continue;
				ArchiveFile archive(candidate);
				if(!archive.Open())continue;
				for(auto entry : archive.GetEntryList(name))
				{
					if(!File::IsEqualsPath(path, dir + entry->GetDirectory() + name))continue;
					if(!match.empty()){
						Logger::WriteTop(path + L": ambiguous archive path");
						return NULL;
					}
					match = candidate;
				}
			}
		}
		if(dir == root)break;
		dir = PathProperty::GetFileDirectory(dir.substr(0, dir.size()-1));
	}
	if(match.empty() || !FileManager::GetBase()->AddArchiveFile(match))return NULL;
	auto info = ScriptInformation::CreateScriptInformation(path, false);
	if(info != NULL)info->SetArchivePath(match);
	return info;
}

void SystemController::Reset()
{
	EFileManager* fileManager = EFileManager::GetInstance();
	fileManager->ResetArchiveFile();

	DnhConfiguration* config = DnhConfiguration::CreateInstance();
	if(auto* run = EditorRun::Current()){
		if(run->Poll())return;
		auto main = ScriptInformation::CreateScriptInformation(run->script);
		if(main == NULL || main->GetType() != ScriptInformation::TYPE_SINGLE){
			run->Fail(4, L"Expected a Single script", run->script);
			return;
		}
		if(run->Poll())return;
		auto player = ScriptInformation::CreateScriptInformation(run->player);
		if(player == NULL || player->GetType() != ScriptInformation::TYPE_PLAYER){
			run->Fail(4, L"Expected a Player script", run->player);
			return;
		}
		if(run->Poll())return;
		sceneManager_->TransStgScene(main, player, NULL);
		if(!run->Poll())run->Ready();
		return;
	}
	std::wstring pathPackageScript = config->GetPackageScriptPath();
	if(pathPackageScript.size() == 0)
	{
		infoSystem_->UpdateFreePlayerScriptInformationList();
		sceneManager_->TransTitleScene();
	}
	else
	{
		ref_count_ptr<ScriptInformation> info = FindPackageMain(pathPackageScript);
		if(info == NULL){
			std::wstring reason = ErrorUtility::GetFileNotFoundErrorMessage(pathPackageScript);
			Logger::WriteTop(reason);
			ShowErrorDialog(reason);
			PostQuitMessage(1);
			return;
		}
		sceneManager_->TransPackageScene(info, true);
	}
}
void SystemController::ClearTaskWithoutSystem()
{
	std::set<const std::type_info*> listInfo;
	listInfo.insert(&typeid(SystemTransitionEffectTask));
	listInfo.insert(&typeid(SystemResidentTask));

	ETaskManager* taskManager = ETaskManager::GetInstance();
	taskManager->RemoveTaskWithoutTypeInfo(listInfo);
}
void SystemController::ShowErrorDialog(std::wstring msg)
{
	HWND hParent = EDirectGraphics::GetInstance()->GetAttachedWindowHandle();
	ErrorDialog dialog(hParent);
	dialog.ShowModal(msg);
}

/**********************************************************
//SceneManager
**********************************************************/
SceneManager::SceneManager()
{
}
SceneManager::~SceneManager()
{
}
void SceneManager::TransTitleScene()
{
	EDirectInput* input = EDirectInput::GetInstance();
	input->ClearKeyState();

	TransitionManager* transitionManager = SystemController::GetInstance()->GetTransitionManager();
	transitionManager->DoFadeOut();
	SystemController::GetInstance()->ClearTaskWithoutSystem();

	ETaskManager* taskManager = ETaskManager::GetInstance();
	ref_count_ptr<TitleScene> task = new TitleScene();
	taskManager->AddTask(task);
	taskManager->AddWorkFunction(TTaskFunction<TitleScene>::Create(
		task, &TitleScene::Work), TitleScene::TASK_PRI_WORK);
	taskManager->AddRenderFunction(TTaskFunction<TitleScene>::Create(
		task, &TitleScene::Render), TitleScene::TASK_PRI_RENDER);
}
void SceneManager::TransScriptSelectScene(int type)
{
	EDirectInput* input = EDirectInput::GetInstance();
	input->ClearKeyState();

	TransitionManager* transitionManager = SystemController::GetInstance()->GetTransitionManager();
	transitionManager->DoFadeOut();
	SystemController::GetInstance()->ClearTaskWithoutSystem();

	ETaskManager* taskManager = ETaskManager::GetInstance();
	ref_count_ptr<ScriptSelectScene> task = new ScriptSelectScene();
	taskManager->AddTask(task);
	taskManager->AddWorkFunction(TTaskFunction<ScriptSelectScene>::Create(
		task, &ScriptSelectScene::Work), ScriptSelectScene::TASK_PRI_WORK);
	taskManager->AddRenderFunction(TTaskFunction<ScriptSelectScene>::Create(
		task, &ScriptSelectScene::Render), ScriptSelectScene::TASK_PRI_RENDER);

	ref_count_ptr<ScriptSelectModel> model = NULL;
	if(type == ScriptSelectScene::TYPE_SINGLE || 
		type == ScriptSelectScene::TYPE_PLURAL || 
		type == ScriptSelectScene::TYPE_STAGE || 
		type == ScriptSelectScene::TYPE_PACKAGE || 
		type == ScriptSelectScene::TYPE_DIR || 
		type == ScriptSelectScene::TYPE_ALL )
	{
		std::wstring dir = EPathProperty::GetStgScriptRootDirectory();
		SystemInformation* systemInfo = SystemController::GetInstance()->GetSystemInformation();
		if(type == ScriptSelectScene::TYPE_DIR)
		{
			dir = systemInfo->GetLastScriptSearchDirectory();
		}
		ScriptSelectFileModel* fileModel = new ScriptSelectFileModel(type, dir);
		std::wstring pathWait = systemInfo->GetLastSelectedScriptPath();
		fileModel->SetWaitPath(pathWait);
		model = fileModel;
	}
	task->SetModel(model);
}
void SceneManager::TransScriptSelectScene_All()
{
	TransScriptSelectScene(ScriptSelectScene::TYPE_ALL);
}
void SceneManager::TransScriptSelectScene_Single()
{
	TransScriptSelectScene(ScriptSelectScene::TYPE_SINGLE);
}
void SceneManager::TransScriptSelectScene_Plural()
{
	TransScriptSelectScene(ScriptSelectScene::TYPE_PLURAL);
}
void SceneManager::TransScriptSelectScene_Stage()
{
	TransScriptSelectScene(ScriptSelectScene::TYPE_STAGE);
}
void SceneManager::TransScriptSelectScene_Package()
{
	TransScriptSelectScene(ScriptSelectScene::TYPE_PACKAGE);
}
void SceneManager::TransScriptSelectScene_Directory()
{
	TransScriptSelectScene(ScriptSelectScene::TYPE_DIR);
}
void SceneManager::TransScriptSelectScene_Last()
{
	int type = SystemController::GetInstance()->GetSystemInformation()->GetLastSelectScriptSceneType();
	TransScriptSelectScene(type);
}
void SceneManager::TransStgScene(ref_count_ptr<ScriptInformation> infoMain, ref_count_ptr<ScriptInformation> infoPlayer, ref_count_ptr<ReplayInformation> infoReplay)
{
	EDirectInput* input = EDirectInput::GetInstance();
	input->ClearKeyState();

	try
	{
		//STGシーン初期化
		ref_count_ptr<StgSystemInformation> infoStgSystem = new StgSystemInformation();
		infoStgSystem->SetMainScriptInformation(infoMain);
		ref_count_ptr<StgSystemController> task = new EStgSystemController();

		//STGタスク初期化
		ETaskManager* taskManager = ETaskManager::GetInstance();
		task->Initialize(infoStgSystem);
		task->Start(infoPlayer, infoReplay);

		//タスククリア
		TransitionManager* transitionManager = SystemController::GetInstance()->GetTransitionManager();
		transitionManager->DoFadeOut();
		SystemController::GetInstance()->ClearTaskWithoutSystem();

		//STGタスク登録
		taskManager->AddTask(task);
		taskManager->AddWorkFunction(TTaskFunction<StgSystemController>::Create(
			task, &StgSystemController::Work), StgSystemController::TASK_PRI_WORK);
		taskManager->AddRenderFunction(TTaskFunction<StgSystemController>::Create(
			task, &StgSystemController::Render), StgSystemController::TASK_PRI_RENDER);
	}
	catch(gstd::wexception& e)
	{
		if(EditorRun::Current()){ EditorRun::Failure(e.what()); return; }
		StartupLog::Detail("scene.stage");
		Logger::WriteTop(e.what());

		SystemController* system = SystemController::GetInstance();
		system->ShowErrorDialog(e.what());
		system->GetSceneManager()->TransScriptSelectScene_Last();
	}
}

void SceneManager::TransStgScene(ref_count_ptr<ScriptInformation> infoMain, ref_count_ptr<ReplayInformation> infoReplay)
{
	try
	{
		std::wstring replayPlayerID = infoReplay->GetPlayerScriptID();
		std::wstring replayPlayerScriptFileName = infoReplay->GetPlayerScriptFileName();

		//自機を検索
		ref_count_ptr<ScriptInformation> infoPlayer;
		std::vector<ref_count_ptr<ScriptInformation> > listPlayer;
		std::vector<std::wstring> listPlayerPath = infoMain->GetPlayerList();
		if(listPlayerPath.size() == 0)
		{
			listPlayer = 
				SystemController::GetInstance()->GetSystemInformation()->GetFreePlayerScriptInformationList();
		}
		else
		{
			listPlayer = infoMain->CreatePlayerScriptInformationList();
		}

		for(int iPlayer = 0 ; iPlayer < listPlayer.size() ; iPlayer++)
		{
			ref_count_ptr<ScriptInformation> tInfo = listPlayer[iPlayer];
			if(tInfo->GetID() != replayPlayerID)continue;
			std::wstring tPlayerScriptFileName = PathProperty::GetFileName(tInfo->GetScriptPath());
			if(tPlayerScriptFileName != replayPlayerScriptFileName)continue;

			infoPlayer = tInfo;
			break;
		}

		if(infoPlayer == NULL)
		{
			std::wstring log = StringUtility::Format(L"自機スクリプトが見つかりません:[%s]", replayPlayerScriptFileName.c_str());
			throw gstd::wexception(log.c_str());
		}

		TransStgScene(infoMain, infoPlayer, infoReplay);
	}
	catch(gstd::wexception& e)
	{
		StartupLog::Detail("scene.replay");
		Logger::WriteTop(e.what());

		SystemController* system = SystemController::GetInstance();
		system->ShowErrorDialog(e.what());
		system->GetSceneManager()->TransScriptSelectScene_Last();
	}

}
void SceneManager::TransPackageScene(ref_count_ptr<ScriptInformation> infoMain, bool bOnlyPackage)
{
	EDirectInput* input = EDirectInput::GetInstance();
	input->ClearKeyState();

	try
	{
		//STGシーン初期化
		ref_count_ptr<StgSystemInformation> infoStgSystem = new StgSystemInformation();
		infoStgSystem->SetMainScriptInformation(infoMain);
		ref_count_ptr<StgSystemController> task = NULL;
		if(!bOnlyPackage)
			task = new EStgSystemController();
		else 
			task = new PStgSystemController();

		//STGタスク初期化
		ETaskManager* taskManager = ETaskManager::GetInstance();
		task->Initialize(infoStgSystem);
		task->Start(NULL, NULL);

		//タスククリア
		TransitionManager* transitionManager = SystemController::GetInstance()->GetTransitionManager();
		transitionManager->DoFadeOut();
		SystemController::GetInstance()->ClearTaskWithoutSystem();

		//STGタスク登録
		taskManager->AddTask(task);
		taskManager->AddWorkFunction(TTaskFunction<StgSystemController>::Create(
			task, &StgSystemController::Work), StgSystemController::TASK_PRI_WORK);
		taskManager->AddRenderFunction(TTaskFunction<StgSystemController>::Create(
			task, &StgSystemController::Render), StgSystemController::TASK_PRI_RENDER);
	}
	catch(gstd::wexception& e)
	{
		StartupLog::Detail("scene.package");
		Logger::WriteTop(e.what());

		SystemController* system = SystemController::GetInstance();
		system->ShowErrorDialog(e.what());
		if(!bOnlyPackage)
		{
			system->GetSceneManager()->TransScriptSelectScene_Last();
		}
		else
		{
			EApplication::GetInstance()->End();
		}

	}
}

/**********************************************************
//TransitionManager
**********************************************************/
TransitionManager::TransitionManager()
{
}
TransitionManager::~TransitionManager()
{
}
void TransitionManager::_CreateCurrentSceneTexture()
{
	DirectGraphics* graphics = EDirectGraphics::GetInstance();
	WorkRenderTaskManager* taskManager = ETaskManager::GetInstance();
	TextureManager* textureManager = ETextureManager::GetInstance();
	ref_count_ptr<Texture> texture = textureManager->GetTexture(TextureManager::TARGET_TRANSITION);

	if(!graphics->SetRenderTarget(texture))return;
	graphics->ClearRenderTarget();
	if(!graphics->BeginScene())return;
	taskManager->CallRenderFunction();
	graphics->EndScene();
	graphics->SetRenderTarget(NULL);
}
void TransitionManager::_AddTask(ref_count_ptr<TransitionEffect> effect)
{
	WorkRenderTaskManager* taskManager = ETaskManager::GetInstance();
	taskManager->RemoveTask(typeid(SystemTransitionEffectTask));

	ref_count_ptr<SystemTransitionEffectTask> task = new SystemTransitionEffectTask();
	task->SetTransition(effect);
	taskManager->AddTask(task);
	taskManager->AddWorkFunction(TTaskFunction<SystemTransitionEffectTask>::Create(
		task, &SystemTransitionEffectTask::Work), TASK_PRI);
	taskManager->AddRenderFunction(TTaskFunction<SystemTransitionEffectTask>::Create(
		task, &SystemTransitionEffectTask::Render), TASK_PRI);
}
void TransitionManager::DoFadeOut()
{
	TextureManager* textureManager = ETextureManager::GetInstance();
	ref_count_ptr<Texture> texture = textureManager->GetTexture(TextureManager::TARGET_TRANSITION);
	_CreateCurrentSceneTexture();

	ref_count_ptr<TransitionEffect_FadeOut> effect = new TransitionEffect_FadeOut();
	effect->Initialize(10, texture);
	_AddTask(effect);

	EFpsController* fpsController = EFpsController::GetInstance();
	fpsController->SetCriticalFrame();
}

//SystemTransitionEffectTask
void SystemTransitionEffectTask::Work()
{
	TransitionEffectTask::Work();
	if(effect_ != NULL && effect_->IsEnd())
	{
		WorkRenderTaskManager* taskManager = ETaskManager::GetInstance();
		taskManager->RemoveTask(this);
		return;
	}
}
void SystemTransitionEffectTask::Render()
{
	TransitionEffectTask::Render();
}

/**********************************************************
//SystemInformation
**********************************************************/
SystemInformation::SystemInformation()
{
	lastSelectScriptSceneType_ = ScriptSelectScene::TYPE_SINGLE;
	lastTitleSelectedIndex_ = 0;
	dirLastScriptSearch_ = EPathProperty::GetStgScriptRootDirectory();

	lastPlayerSelectIndex_ = 0;
}
SystemInformation::~SystemInformation()
{

}
void SystemInformation::_SearchFreePlayerScript(std::wstring dir)
{
	listFreePlayer_ = ScriptInformation::FindPlayerScriptInformationList(dir);
	for(int iPlayer = 0 ; iPlayer < listFreePlayer_.size() ; iPlayer++)
	{
		ref_count_ptr<ScriptInformation> info = listFreePlayer_[iPlayer];
		std::wstring path = info->GetScriptPath();
		std::wstring log = StringUtility::Format(L"自機スクリプト：%s", path.c_str());
		ELogger::WriteTop(log);
	}
}
void SystemInformation::UpdateFreePlayerScriptInformationList()
{
	listFreePlayer_.clear();
	std::wstring dir = EPathProperty::GetPlayerScriptRootDirectory();
	_SearchFreePlayerScript(dir);

	//ソート
	std::sort(listFreePlayer_.begin(), listFreePlayer_.end(), ScriptInformation::PlayerListSort());
}

/**********************************************************
//SystemResidentTask
**********************************************************/
SystemResidentTask::SystemResidentTask()
{
	DirectGraphics* graphics = DirectGraphics::GetBase();
	int screenWidth = graphics->GetScreenWidth();
	int screenHeight = graphics->GetScreenHeight();

	textFps_.SetFontColorTop(D3DCOLOR_ARGB(255,160,160,255));
	textFps_.SetFontColorBottom(D3DCOLOR_ARGB(255,64,64,255));
	textFps_.SetFontBorderType(directx::DxFont::BORDER_FULL);
	textFps_.SetFontBorderColor(D3DCOLOR_ARGB(255,255,255,255));
	textFps_.SetFontBorderWidth(2);
	textFps_.SetFontSize(14);
	textFps_.SetFontBold(true);
	textFps_.SetMaxWidth(screenWidth - 8);
	textFps_.SetHorizontalAlignment(DxText::ALIGNMENT_RIGHT);
	textFps_.SetPosition(0, screenHeight - 20);
}
SystemResidentTask::~SystemResidentTask()
{
}
void SystemResidentTask::RenderFps()
{
	WorkRenderTaskManager* taskManager = ETaskManager::GetInstance();
	if(taskManager->GetTask(typeid(EStgSystemController)) != NULL)return;
	if(taskManager->GetTask(typeid(PStgSystemController)) != NULL)return;

	DirectGraphics* graphics = DirectGraphics::GetBase();
	graphics->SetBlendMode(DirectGraphics::MODE_BLEND_ALPHA);
	graphics->SetZBufferEnable(false);
	graphics->SetZWriteEnalbe(false);
	graphics->SetFogEnable(false);

	EFpsController* fpsController = EFpsController::GetInstance();
	float fps = fpsController->GetCurrentWorkFps();
	textFps_.SetText(StringUtility::Format(L"%.2ffps", fps));
	textFps_.Render();
}
