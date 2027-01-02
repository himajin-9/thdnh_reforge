#include "EditorLaunch.hpp"
#include "../Common/StgStageScript.hpp"
#include "../../GcLib/gstd/ScriptSource.hpp"
#include "../../GcLib/gstd/EditorRun.hpp"
#include "EditorCapabilities.hpp"
#include "../../GcLib/gstd/PlayProfile.hpp"
#include"GcLibImpl.hpp"
#include "PlayReport.hpp"
#include "../Common/DnhApplication.hpp"
#include "../../GcLib/directx/PixelWindow.hpp"

/**********************************************************
WinMain
**********************************************************/
static int RunGame();

static void CheckScript(EditorRun::Run& run)
{
	// Read once so header selection and compilation see identical bytes.
	gstd::ScriptEncoding::Source input;
	try {
		ManagedFileReader reader(new File(run.script), NULL);
		if(!reader.Open()){
			run.Fail(3, L"Cannot read script", run.script);
			return;
		}
		std::vector<char> source;
		gstd::ScriptSource::Read(reader, reader.GetFileSize(), run.script, source, false);
		input = gstd::ScriptEncoding::Prepare(std::move(source));
	}
	catch(gstd::wexception& error){
		run.Fail(3, error.what(), run.script);
		return;
	}

	try {
		auto info = ScriptInformation::CreateScriptInformation(run.script, L"", input);
		if(info == NULL || info->GetType() != ScriptInformation::TYPE_SINGLE){
			run.Fail(4, L"Expected a Single script", run.script);
			return;
		}
		StgStageScript::CheckSource(run.script, input);
	}
	catch(gstd::wexception& error){
		// Preserve an earlier diagnostic with mapped include coordinates.
		run.Fail(4, error.what(), run.script);
	}
}

int APIENTRY wWinMain(HINSTANCE hInstance,
                        HINSTANCE hPrevInstance,
                        LPWSTR lpCmdLine,
                        int nCmdShow )
{
	const int editorResult = EditorCapabilities::Dispatch(lpCmdLine);
	if(editorResult >= 0)return editorResult;
	if(lpCmdLine && wcsstr(lpCmdLine, L"--")){
		EditorLaunch::Request request;
		int status = EditorLaunch::ReadCommandLine(request);
		if(status == EditorLaunch::Ready){
			EditorLaunch::Session session;
			status = session.Prepare(request);
			if(status != EditorLaunch::Ready)return status;
			EditorRun::Run run(session.LogHandle(), session.StopHandle(), request.script, request.player, request.config, request.diagnostics);
			if(!SetCurrentDirectoryW(request.workdir.c_str()))run.Fail(3, L"Cannot set working directory");
			if(!run.Poll()){
				gstd::ScriptClientBase::EnableEditorIncludes();
				try {
					if(request.check)CheckScript(run);
					else RunGame();
				}
				catch(...) { run.Fail(5, L"Application failed"); }
			}
			return run.Finish();
		}
		if(status != EditorLaunch::Normal)return status;
	}
	return RunGame();
}

static int RunGame()
{
	PixelWindow::EnableDpiAwareness(true);
	return DnhApplication::Run([](DnhConfiguration* config)
	{
		config->ApplyBenchmarkProfile();
		if(config->BenchmarkMode()){
			gstd::FpsController::EnableBenchmark();
			StartupLog::Write("benchmark active, play profiling disabled\r\n");
		}else if(config->PlayProfile()){
			PlayProfile::requested = true;
			StartupLog::Write(config->PlayProfile() == 2 ? "play profiling api, timing markers ignored\r\n" : "play profiling basic, timing markers ignored\r\n");
		}
		DnhApplication::StartServices(config->IsLogFile(), config->IsLogWindow());
		EApplication* app = EApplication::CreateInstance();
		return app;
	}, []()
	{
		PlayProfile::Finish();
		EApplication::DeleteInstance();
	});
}
