#include"GcLibImpl.hpp"
#include "../Common/DnhApplication.hpp"
#include "../../GcLib/directx/PixelWindow.hpp"
#include"MainWindow.hpp"


/**********************************************************
WinMain
**********************************************************/
int APIENTRY wWinMain(HINSTANCE hInstance,
                        HINSTANCE hPrevInstance,
                        LPWSTR lpCmdLine,
                        int nCmdShow )
{
	PixelWindow::EnableDpiAwareness(false);
	return DnhApplication::Run([](DnhConfiguration* config)
	{
		DnhApplication::StartServices(config->IsLogFile(), config->IsLogWindow());
		// Register common controls before creating dialogs and child windows.
		EApplication* app = EApplication::CreateInstance();
		MainWindow* wndMain = MainWindow::CreateInstance();
		wndMain->Initialize();
		return app;
	}, []()
	{
		EApplication::DeleteInstance();
		MainWindow::DeleteInstance();
	});
}
