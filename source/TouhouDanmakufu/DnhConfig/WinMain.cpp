#include"GcLibImpl.hpp"
#include "../Common/DnhApplication.hpp"
#include"MainWindow.hpp"


/**********************************************************
WinMain
**********************************************************/
int WINAPI wWinMain(HINSTANCE hInstance,
                        HINSTANCE hPrevInstance,
                        LPWSTR lpCmdLine,
                        int nCmdShow )
{
	return DnhApplication::Run([](DnhConfiguration*)
	{
		DnhApplication::StartServices(false, false);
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
