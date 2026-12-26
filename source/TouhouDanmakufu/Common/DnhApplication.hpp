#pragma once
#include "../../GcLib/gstd/EditorRun.hpp"

#include "DnhCommon.hpp"
#include "DnhGcLibImpl.hpp"
#include "../../GcLib/gstd/StartupLog.hpp"

namespace DnhApplication {
	inline void StartServices(bool logFile, bool logWindow)
	{
		ELogger* logger = ELogger::CreateInstance();
		logger->Initialize(logFile, logWindow);
		EPathProperty::CreateInstance();
	}

	// Each executable owns its application type, window and optional profiler.
	template<class Prepare, class Shutdown>
	int Run(Prepare prepare, Shutdown shutdown)
	{
		if(!EditorRun::Current())StartupLog::Start();
		gstd::DebugUtility::DumpMemoryLeaksOnExit();
		try
		{
			auto* config = DnhConfiguration::CreateInstance();
			if(EditorRun::Done()){
				DnhConfiguration::DeleteInstance();
				return 1;
			}
			auto* app = prepare(config);
			StartupLog::Write("application init\r\n");
			app->Initialize();
			StartupLog::Write("running\r\n");
			app->Run();
		}
		catch(std::exception& e)
		{
			std::wstring log = StringUtility::ConvertMultiToWide(e.what());
			EditorRun::Failure(log);
			StartupLog::Write("std exception\r\n");
			Logger::WriteTop(log);
		}
		catch(gstd::wexception& e)
		{
			EditorRun::Failure(e.what());
			StartupLog::Write("wide exception\r\n");
			Logger::WriteTop(e.what());
		}
//	catch(...)
//	{
//		Logger::WriteTop("ïsñæÇ»ÉGÉâÅ[");
//	}

		shutdown();
		EPathProperty::DeleteInstance();
		ELogger::DeleteInstance();
		DnhConfiguration::DeleteInstance();
		StartupLog::Write("exit\r\n");
		return 0;
	}
}
