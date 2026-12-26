#include"Application.hpp"
#include "EditorRun.hpp"
#include "StartupLog.hpp"
#include"Logger.hpp"

using namespace gstd;

/**********************************************************
//Application
**********************************************************/
Application* Application::thisBase_ = NULL;
Application::Application() : bAppRun_(false), bAppActive_(false)
{
	::InitCommonControls();
}
Application::~Application()
{
	thisBase_=NULL;
}
bool Application::Initialize()
{
	if(thisBase_!=NULL)return false;
	thisBase_ = this;
	hAppInstance_ = ::GetModuleHandle(NULL);
	bAppRun_= true;
	bAppActive_=true;
	return true;
}
bool Application::Run()
{
	if(bAppRun_==false)
	{
		return false;
	}

	try
	{
		bool res = _Initialize();
		if(res == false)
			throw gstd::wexception(L"初期化中に例外が発生しました。");
	}
	catch(std::exception& e)
	{
		if(EditorRun::Current())EditorRun::Failure(StringUtility::ConvertMultiToWide(e.what()));
		StartupLog::Detail("init.std");
		std::wstring log = StringUtility::ConvertMultiToWide(e.what());
		Logger::WriteTop(log);
		Logger::WriteTop(L"初期化中に例外が発生しました。強制終了します。");
		bAppRun_ = false;
	}
	catch(gstd::wexception& e)
	{
		EditorRun::Failure(e.what());
		StartupLog::Detail("init.wide");
		std::wstring log = e.what();
		Logger::WriteTop(log);
		Logger::WriteTop(L"初期化中に例外が発生しました。強制終了します。");
		bAppRun_ = false;
	}
	catch(...)
	{
		EditorRun::Failure(L"Initialization failed");
		StartupLog::Detail("init.unknown");
		Logger::WriteTop(L"初期化中に例外が発生しました。強制終了します。");
		bAppRun_ = false;
	}

	MSG msg;
	while(true)
	{	
		if(bAppRun_ == false || EditorRun::Done())break;
		if(::PeekMessage(&msg,0,0,0,PM_NOREMOVE))
		{
			if(!::GetMessage(&msg,NULL,0,0))break;
			::TranslateMessage(&msg);
			::DispatchMessage(&msg);
		}
		else
		{	
			if(bAppActive_ == false)
			{
				Sleep(10);
				continue;
			}
			try
			{
				if(_Loop() == false)break;
			}
			catch(std::exception& e)
			{
				if(EditorRun::Current())EditorRun::Failure(StringUtility::ConvertMultiToWide(e.what()));
				StartupLog::Detail("loop.std");
				std::wstring log = StringUtility::ConvertMultiToWide(e.what());
				Logger::WriteTop(log);
				Logger::WriteTop(L"実行中に例外が発生しました。終了します。");
				break;
			}
			catch(gstd::wexception& e)
			{
				EditorRun::Failure(e.what());
				StartupLog::Detail("loop.wide");
				std::wstring log = e.what();
				Logger::WriteTop(log);
				Logger::WriteTop(L"実行中に例外が発生しました。終了します。");
				break;
			}
//			catch(...)
//			{
//				Logger::WriteTop(L"実行中に例外が発生しました。終了します。");
//				break;
//			}
		}
	}

	bAppRun_ = false;

	try
	{
		bool res = _Finalize();
		if(res == false)
			throw gstd::wexception(L"終了中に例外が発生しました。");
	}
	catch(std::exception& e)
	{
		if(EditorRun::Current())EditorRun::Failure(StringUtility::ConvertMultiToWide(e.what()));
		StartupLog::Detail("finalize.std");
		std::wstring log = StringUtility::ConvertMultiToWide(e.what());
		Logger::WriteTop(log);
		Logger::WriteTop(L"正常に終了できませんでした。");
	}
	catch(gstd::wexception& e)
	{
		EditorRun::Failure(e.what());
		StartupLog::Detail("finalize.wide");
		std::wstring log = e.what();
		Logger::WriteTop(log);
		Logger::WriteTop(L"正常に終了できませんでした。");
		bAppRun_ = false;
	}
	catch(...)
	{
		StartupLog::Detail("finalize.unknown");
		Logger::WriteTop(L"正常に終了できませんでした。");
	}
	return true;
}

