#include"GcLibImpl.hpp"
#include "../../GcLib/gstd/EditorRun.hpp"
#include "../../Reforge.h"
#include "../../ReforgeIcon.hpp"
#include "../../GcLib/gstd/IntegerConversion.hpp"
#include "../../GcLib/directx/PixelWindow.hpp"
#include "../../GcLib/gstd/StartupLog.hpp"
#include"System.hpp"
#include"StgScene.hpp"
#include "Benchmark.hpp"
#include "PlayReport.hpp"

std::unique_ptr<PlayProfile::Session> PlayProfile::session;

/**********************************************************
//EApplication
**********************************************************/
EApplication::EApplication()
{

}
EApplication::~EApplication()
{

}
bool EApplication::_Initialize()
{
	ELogger* logger = ELogger::GetInstance();
	Logger::WriteTop(L"アプリケーション初期化");

	EFileManager* fileManager = EFileManager::CreateInstance();
	fileManager->Initialize();

	EFpsController* fpsController = EFpsController::CreateInstance();

	std::wstring appName = REFORGE_TITLE;

	DnhConfiguration* config = DnhConfiguration::CreateInstance();
	std::wstring configWindowTitle = config->GetWindowTitle();
	if(configWindowTitle.size() > 0)
		appName = configWindowTitle;

	//マウス表示
	if(!config->IsMouseVisible())
		WindowUtility::SetMouseVisible(false);

	//DirectX初期化
	EDirectGraphics* graphics = EDirectGraphics::CreateInstance();
	graphics->Initialize();
	if(PlayProfile::requested)PlayProfile::Start(config,graphics);
	PlayProfile::Frame startup("startup");
	HWND hWndMain = graphics->GetWindowHandle();
	WindowLogger::InsertOpenCommandInSystemMenu(hWndMain);
	::SetWindowText(hWndMain, appName.c_str());
	SetReforgeIcon(hWndMain);

	ErrorDialog::SetParentWindowHandle(hWndMain);

	ETextureManager* textureManager = ETextureManager::CreateInstance();
	textureManager->Initialize();

	EShaderManager* shaderManager = EShaderManager::CreateInstance();
	shaderManager->Initialize();

	EMeshManager* meshManager = EMeshManager::CreateInstance();
	meshManager->Initialize();

	EDxTextRenderer* textRenderer = EDxTextRenderer::CreateInstance();
	textRenderer->Initialize();

	EDirectSoundManager* soundManager = EDirectSoundManager::CreateInstance();
	soundManager->Initialize(hWndMain);

	EDirectInput* input = EDirectInput::CreateInstance();
	input->Initialize(hWndMain);

	ETaskManager* taskManager = ETaskManager::CreateInstance();
	taskManager->Initialize();

	gstd::ref_count_ptr<gstd::TaskInfoPanel> panelTask = new gstd::TaskInfoPanel();
	bool bAddTaskPanel = logger->AddPanel(panelTask, L"Task");
	if(bAddTaskPanel)taskManager->SetInfoPanel(panelTask);

	gstd::ref_count_ptr<directx::TextureInfoPanel> panelTexture = new directx::TextureInfoPanel();
	bool bTexturePanel = logger->AddPanel(panelTexture, L"Texture");
	if(bTexturePanel)textureManager->SetInfoPanel(panelTexture);

	gstd::ref_count_ptr<directx::DxMeshInfoPanel> panelMesh = new directx::DxMeshInfoPanel();
	bool bMeshPanel = logger->AddPanel(panelMesh, L"Mesh");
	if(bMeshPanel)meshManager->SetInfoPanel(panelMesh);

	gstd::ref_count_ptr<directx::SoundInfoPanel> panelSound = new directx::SoundInfoPanel();
	bool bSoundPanel = logger->AddPanel(panelSound, L"Sound");
	if(bSoundPanel)soundManager->SetInfoPanel(panelSound);

	gstd::ref_count_ptr<gstd::ScriptCommonDataInfoPanel> panelCommonData = logger->GetScriptCommonDataInfoPanel();
	logger->AddPanel(panelCommonData, L"Common Data");

	gstd::ref_count_ptr<ScriptInfoPanel> panelScript = new ScriptInfoPanel();
	logger->AddPanel(panelScript, L"Script");

	if(config->IsLogWindow())
	{
		logger->LoadState();
		logger->SetWindowVisible(true);
	}

	SystemController* systemController = SystemController::CreateInstance();
	if(EditorRun::Done())return true;
	if(config->BenchmarkMode())benchmark::scene.reset(new benchmark::Scene(config));
	else systemController->Reset();

	Logger::WriteTop(L"アプリケーション初期化完了");

	return true;
}
bool EApplication::_Loop()
{
	ELogger* logger = ELogger::GetInstance();
	ETaskManager* taskManager = ETaskManager::GetInstance();
	EFpsController* fpsController = EFpsController::GetInstance();
	EDirectGraphics* graphics = EDirectGraphics::GetInstance();

	if(benchmark::scene){
		try {return benchmark::scene->Step(graphics);}
		catch(...){
			benchmark::scene->Finish("failed");
			throw;
		}
	}
	PlayProfile::Frame frame("menu");
	HWND hWndFocused = ::GetForegroundWindow();
	HWND hWndGraphics = graphics->GetWindowHandle();
	HWND hWndLogger = ELogger::GetInstance()->GetWindowHandle();
	if(hWndFocused != hWndGraphics && hWndFocused != hWndLogger)
	{
		//非アクティブ時は動作しない
		gstd::FpsController::TraceScope wait(gstd::FpsController::TraceScope::InactiveWait);
		if(PlayProfile::current)PlayProfile::current->scene = "inactive";
		::Sleep(10);
		return true;
	}

	if(!graphics->PrepareFrame()){
		if(PlayProfile::current)PlayProfile::current->lost = true;
		fpsController->Wait();
		return true;
	}
	EDirectInput* input = EDirectInput::GetInstance();
	input->Update();
	if(input->GetKeyState(DIK_LCONTROL) == KEY_HOLD &&
		input->GetKeyState(DIK_LSHIFT) == KEY_HOLD &&
		input->GetKeyState(DIK_R) == KEY_PUSH)
	{
		//リセット
		SystemController* systemController = SystemController::CreateInstance();
		systemController->Reset();
		if(PlayProfile::current)PlayProfile::current->retry = true;
	}
	
	using Phase = gstd::FpsController::PhaseScope;
	{
		Phase phase(Phase::Work);
		if(PlayProfile::current)PlayProfile::current->updated = true;
		taskManager->CallWorkFunction();
	}

	if(!fpsController->IsSkip() && graphics->BeginScene())
	{
		Phase phase(Phase::Render);
		taskManager->CallRenderFunction();
		phase.SwitchTo(Phase::Present);
		graphics->EndScene();
		if(PlayProfile::current)PlayProfile::current->rendered = graphics->IsDeviceReady();
	}

	if(PlayProfile::current && !graphics->IsDeviceReady())PlayProfile::current->lost = true;
	fpsController->Wait();

	//ログ関連
	SYSTEMTIME time;
	GetLocalTime(&time);
	std::wstring fps = StringUtility::Format(L"Work：%.2ffps、Draw：%.2ffps",
		fpsController->GetCurrentWorkFps(), 
		fpsController->GetCurrentRenderFps());
	logger->SetInfo(0, L"fps", fps);

	int widthConfig = graphics->GetConfigData().GetScreenWidth();
	int heightConfig = graphics->GetConfigData().GetScreenHeight();
	int widthScreen = gstd::ClampInt32(widthConfig * graphics->GetScreenWidthRatio());
	int heightScreen = gstd::ClampInt32(heightConfig * graphics->GetScreenHeightRatio());

	std::wstring screen = StringUtility::Format(L"width：%d/%d、height：%d/%d",
		widthScreen, widthConfig, 
		heightScreen, heightConfig);
	logger->SetInfo(1, L"screen", screen);

	logger->SetInfo(2, L"font cache", 
		StringUtility::Format(L"%d", EDxTextRenderer::GetInstance()->GetCacheCount() ));
	
	//高速動作
	int fastModeKey = fpsController->GetFastModeKey();
	if(input->GetKeyState(fastModeKey) == KEY_HOLD)
	{
		if(!fpsController->IsFastMode())
			fpsController->SetFastMode(true);
	}
	else if(input->GetKeyState(fastModeKey) == KEY_PULL || input->GetKeyState(fastModeKey) == KEY_FREE)
	{
		if(fpsController->IsFastMode())
			fpsController->SetFastMode(false);
	}
	return true;
}
bool EApplication::_Finalize()
{
	PlayProfile::Frame shutdown("shutdown");
	Logger::WriteTop(L"アプリケーション終了処理開始");
	if(benchmark::scene){
		benchmark::scene->Finish("closed");
		benchmark::scene.reset();
	}
	SystemController::DeleteInstance();
	ETaskManager::DeleteInstance();
	EFileManager::GetInstance()->EndLoadThread();
	EDirectInput::DeleteInstance();
	EDirectSoundManager::DeleteInstance();
	EDxTextRenderer::DeleteInstance();
	EMeshManager::DeleteInstance();
	EShaderManager::DeleteInstance();
	ETextureManager::DeleteInstance();
	EDirectGraphics::DeleteInstance();
	EFpsController::DeleteInstance();
	EFileManager::DeleteInstance();

	ELogger* logger = ELogger::GetInstance();
	if(!EditorRun::Current())logger->SaveState();

	Logger::WriteTop(L"アプリケーション終了処理完了");
	return true;
}




/**********************************************************
//EDirectGraphics
**********************************************************/
EDirectGraphics::EDirectGraphics()
{

}
EDirectGraphics::~EDirectGraphics()
{
}
bool EDirectGraphics::Initialize()
{
	DnhConfiguration* dnhConfig = DnhConfiguration::GetInstance();
	int screenWidth = dnhConfig->GetScreenWidth();
	int screenHeight = dnhConfig->GetScreenHeight();
	int screenMode = dnhConfig->GetScreenMode();
	int windowSize = dnhConfig->GetWindowSize();

	bool bUserSize = screenWidth != 640 || screenHeight != 480;
	if(!bUserSize)
	{
		if(windowSize == DnhConfiguration::WINDOW_SIZE_640x480 && screenWidth > 640)
			windowSize = DnhConfiguration::WINDOW_SIZE_800x600;
		if(windowSize == DnhConfiguration::WINDOW_SIZE_800x600 && screenWidth > 800)
			windowSize = DnhConfiguration::WINDOW_SIZE_960x720;
		if(windowSize == DnhConfiguration::WINDOW_SIZE_960x720 && screenWidth > 960)
			windowSize = DnhConfiguration::WINDOW_SIZE_1280x960;
		if(windowSize == DnhConfiguration::WINDOW_SIZE_1280x960 && screenWidth > 1280)
			windowSize = DnhConfiguration::WINDOW_SIZE_1600x1200;
		if(windowSize == DnhConfiguration::WINDOW_SIZE_1600x1200 && screenWidth > 1600)
			windowSize = DnhConfiguration::WINDOW_SIZE_1920x1200;
	}


	bool bShowWindow = screenMode == DirectGraphics::SCREENMODE_FULLSCREEN ||
						windowSize == DnhConfiguration::WINDOW_SIZE_640x480;

	DirectGraphicsConfig dxConfig;
	dxConfig.SetScreenWidth(screenWidth);
	dxConfig.SetScreenHeight(screenHeight);
	dxConfig.SetShowWindow(bShowWindow);
	bool res = DirectGraphicsPrimaryWindow::Initialize(dxConfig);

	int wWidth = ::GetSystemMetrics(SM_CXFULLSCREEN);
	int wHeight = ::GetSystemMetrics(SM_CYFULLSCREEN);
	bool bFullScreenEnable = screenWidth <= wWidth && screenHeight <= wHeight;
	
	//コンフィグ反映
	if(screenMode == DirectGraphics::SCREENMODE_FULLSCREEN && bFullScreenEnable)
	{
		ChangeScreenMode();
	}
	else
	{	
		if(windowSize != DnhConfiguration::WINDOW_SIZE_640x480 || bUserSize)
		{
			int width = screenWidth;
			int height = screenHeight;
			if(!bUserSize)
			{
				switch(windowSize)
				{
				case DnhConfiguration::WINDOW_SIZE_800x600:
					width = 800; height = 600;
					break;
				case DnhConfiguration::WINDOW_SIZE_960x720:
					width = 960; height = 720;
					break;
				case DnhConfiguration::WINDOW_SIZE_1280x960:
					width = 1280; height = 960;
					break;
				case DnhConfiguration::WINDOW_SIZE_1600x1200:
					width = 1600; height = 1200;
					break;
				case DnhConfiguration::WINDOW_SIZE_1920x1200:
					width = 1920; height = 1200;
					break;
				}
			}

			SIZE fit = PixelWindow::Fit(min(width, wWidth), min(height, wHeight), screenWidth, screenHeight);
			SIZE frame = PixelWindow::Frame(hWnd_);
			SetBounds(0, 0, fit.cx + frame.cx, fit.cy + frame.cy);
			MoveWindowCenter();
		}
	}
	SetWindowVisible(true);

	RECT client = {};
	::GetClientRect(GetAttachedWindowHandle(), &client);
	char dimensions[128];
	std::snprintf(dimensions, sizeof(dimensions), "buffer=%dx%d client=%ldx%ld\r\n",
		screenWidth, screenHeight, client.right, client.bottom);
	StartupLog::Write(dimensions);
	return res;
}
void EDirectGraphics::SetRenderStateFor2D(int blend)
{
	DirectGraphics* graphics = DirectGraphics::GetBase();
	graphics->SetBlendMode(blend);
	graphics->SetZBufferEnable(false);
	graphics->SetZWriteEnalbe(false);
}
LRESULT EDirectGraphics::_WindowProcedure(HWND hWnd,UINT uMsg,WPARAM wParam,LPARAM lParam)
{
	switch (uMsg)
	{
		case WM_SYSCOMMAND:
		{
			int nId = wParam & 0xffff;
			if (nId == WindowLogger::MENU_ID_OPEN)
			{
				ELogger::GetInstance()->ShowLogWindow();
			}
			break;
		}
	}
	return DirectGraphicsPrimaryWindow::_WindowProcedure(hWnd, uMsg, wParam, lParam);
}
