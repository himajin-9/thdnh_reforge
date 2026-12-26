#pragma once
#include "../../Reforge.h"
#include "BenchmarkReport.hpp"
#include <psapi.h>
#include <memory>

// Executor-only scene. No input polling by the stage, title tasks or replay saves.
namespace benchmark {
using Config = DnhConfiguration;
struct Scenario { const char* name; int shots; };
static const Scenario cases[] = {
    {"all",0}, {"empty",0}, {"shots1000",1000}, {"shots5000",5000},
    {"shots10000",10000}, {"priorities",5000}, {"collision",5000}, {"clear",5000}
};
static_assert(sizeof(cases)/sizeof(*cases) == Config::CASE_COUNT, "scenario list");
#ifdef DNH_BENCH_SMOKE
constexpr int warmup = 3, length = 12;
#else
constexpr int warmup = 600, length = 3600;
#endif

inline long long Clock() {
    LARGE_INTEGER q;
    QueryPerformanceCounter(&q);
    return q.QuadPart;
}
inline double CpuMs() {
    FILETIME start, end, kernel, user;
    if(!GetProcessTimes(GetCurrentProcess(), &start, &end, &kernel, &user))return -1;
    auto ms = [](FILETIME t){return (t.dwHighDateTime*4294967296.0+t.dwLowDateTime)/10000;};
    return ms(kernel)+ms(user);
}
inline unsigned long long WorkingSet() {
    PROCESS_MEMORY_COUNTERS stats{};
    return GetProcessMemoryInfo(GetCurrentProcess(), &stats, sizeof(stats)) ? stats.WorkingSetSize : 0;
}

class Scene {
    HWND window;
    int mode, selection, index;
    double scale, initMs = 0, cpuStart = 0, cpu = -1;
    unsigned long long memory = 0;
    long long previous = 0;
    std::wstring dir;
    std::vector<Row> rows;
    ref_count_ptr<StgSystemController> system;
    FILE *frames = nullptr, *summary = nullptr;
    bool done = false;

    bool Status(const char* state) {
        auto file = _wfopen((dir+L"status.txt").c_str(),L"w");
        if(!file)return false;
        bool ok = fprintf(file,"%s\ncase=%s\nframes=%zu\n",state,cases[index].name,rows.size()) > 0;
        return fclose(file)==0 && ok;
    }
    bool Open(EDirectGraphics* graphics) {
        SYSTEMTIME t;
        GetLocalTime(&t);
        auto root = PathProperty::GetModuleDirectory()+L"benchmark/";
        CreateDirectoryW(root.c_str(),nullptr);
        dir = root + StringUtility::Format(L"%04d%02d%02d-%02d%02d%02d-%03d-%lu",
            t.wYear,t.wMonth,t.wDay,t.wHour,t.wMinute,t.wSecond,t.wMilliseconds,GetCurrentProcessId());
        if(!CreateDirectoryW(dir.c_str(),nullptr)){dir.clear();return false;}
        dir += L"/";
        if(!Status("running"))return false;
        frames = _wfopen((dir+L"frames.csv").c_str(), L"w");
        summary = _wfopen((dir+L"summary.csv").c_str(), L"w");
        if(!frames || !summary)return false;
        fprintf(frames,"case,phase,frame,shots,enemies,items,score,input,x,y,state,update_ms,render_ms,present_ms,wait_ms,active_ms,interval_ms,scripts_ms,objects_ms,collision_ms,clear_ms\n");
        fprintf(summary,"case,updates,renders,skips,elapsed_s,logical_s,work_fps,render_fps,low1_fps,init_ms,clear_max_ms,cpu_ms,working_set_bytes,"
            "active_avg,active_median,active_p95,active_p99,active_max,active_over,active_over_pct,"
            "interval_avg,interval_median,interval_p95,interval_p99,interval_max,interval_over,interval_over_pct\n");
        auto meta = _wfopen((dir+L"settings.txt").c_str(),L"w");
        if(!meta)return false;
        char sha[41] = "unknown";
        auto src = _wfopen((PathProperty::GetModuleDirectory()+L"source-commit.txt").c_str(),L"r");
        if(src){
            if(fscanf(src,"%40[0-9a-fA-F]",sha)!=1 || strlen(sha)!=40)memcpy(sha,"unknown",8);
            fclose(src);
        }
        D3DADAPTER_IDENTIFIER9 gpu{};
        IDirect3D9* d3d = nullptr;
        if(SUCCEEDED(graphics->GetDevice()->GetDirect3D(&d3d))){
            d3d->GetAdapterIdentifier(D3DADAPTER_DEFAULT,0,&gpu);
            d3d->Release();
        }
        OSVERSIONINFOW os{};
        os.dwOSVersionInfoSize=sizeof(os);
        auto version = reinterpret_cast<LONG(WINAPI*)(OSVERSIONINFOW*)>(
            GetProcAddress(GetModuleHandleW(L"ntdll.dll"),"RtlGetVersion"));
        if(version)version(&os);
        char processor[256] = "unknown";
        GetEnvironmentVariableA("PROCESSOR_IDENTIFIER",processor,sizeof(processor));
#ifdef __clang__
        const char* compiler = "Clang " __clang_version__;
#else
        const char* compiler = "MSVC";
#endif
        fprintf(meta,"source=%s\nprofile=1\nproduct=" REFORGE_ID "\nmode=%s\nselection=%s\nwarmup=%d\nmeasure=%d\nseed=12345\ninput=0\nresolution=640x480\nrenderer=D3D9-windowed\nvsync=immediate\nskip=0\n"
            "os_build=%lu\ncpu=%s\ngpu=%s\ndriver=%lld\ncompiler=%s\ngpu_time=unavailable\n",
            sha,mode==Config::BENCH_FIXED?"60":"uncapped",cases[selection].name,warmup,length,
            os.dwBuildNumber,processor,gpu.Description,gpu.DriverVersion.QuadPart,compiler);
        bool ok = !ferror(meta);
        return fclose(meta)==0 && ok;
    }
    void StartCase() {
        const auto start = Clock();
        auto path = EPathProperty::GetSystemResourceDirectory()+L"script/";
        ref_count_ptr<ScriptInformation> main = new ScriptInformation;
        main->SetType(ScriptInformation::TYPE_STAGE);
        main->SetScriptPath(path+L"Benchmark.txt");
        ref_count_ptr<ScriptInformation> player = new ScriptInformation;
        player->SetScriptPath(path+L"BenchmarkPlayer.txt");
        ref_count_ptr<StgSystemInformation> info = new StgSystemInformation;
        info->SetMainScriptInformation(main);
        system = new EStgSystemController;
        system->Initialize(info);
        ref_count_ptr<ScriptCommonData> data = new ScriptCommonData;
        auto real = ScriptClientBase::GetDefaultScriptTypeManager()->get_real_type();
        data->SetValue("scenario",value(real,(long double)index));
        data->SetValue("shots",value(real,(long double)cases[index].shots));
        data->SetValue("clear",value(real,(long double)(warmup+length+1)));
        system->GetCommonDataManager()->SetData("benchmark",data);
        ref_count_ptr<StgStageInformation> stage = new StgStageInformation;
        stage->SetMainScriptInformation(main);
        stage->SetPlayerScriptInformation(player);
        stage->SetMersenneTwisterSeed(12345);
        EDirectInput::GetInstance()->ResetVirtualKeyMap();
        system->StartStgScene(stage,NULL);
        auto obj = system->GetStageController()->GetPlayerObject();
        if(obj==NULL || (cases[index].shots && system->GetStageController()->GetShotManager()
            ->GetEnemyShotDataList()->GetData(9)==NULL))
            throw gstd::wexception(L"Benchmark player or shot data missing");
        obj->SetX(192);
        obj->SetY(410);
        initMs = (Clock()-start)*scale;
        gstd::FpsController::TakeBenchmarkTimes();
        previous = Clock();
    }
    bool FlushCase() {
        if(!frames || !summary)return false;
        for(const auto& r : rows){
            auto phase = r.frame==1 ? "spawn" : r.frame<=warmup ? "warmup" :
                r.frame<=warmup+length ? "measure" : "clear";
            fprintf(frames,"%s,%s,%d,%d,%d,%d,%lld,0,%d,%d,%u,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f\n",
                cases[index].name,phase,r.frame,r.shots,r.enemies,r.items,r.score,r.x,r.y,r.state,
                r.work,r.render,r.present,r.wait,r.active,r.interval,r.scripts,r.objects,r.collision,r.clear);
        }
        Summarize(summary,cases[index].name,rows,warmup,length,initMs,cpu,memory);
        return fflush(frames)==0 && fflush(summary)==0 && !ferror(frames) && !ferror(summary);
    }
public:
    explicit Scene(Config* cfg) : mode(cfg->BenchmarkMode()), selection(cfg->BenchmarkCase()),
        index(selection ? selection : 1) {
        LARGE_INTEGER freq;
        QueryPerformanceFrequency(&freq);
        scale = 1000.0/freq.QuadPart;
        rows.reserve(warmup+length+1);
        window = EDirectGraphics::GetInstance()->GetWindowHandle();
        EFpsController::GetInstance()->SetTimerEnable(mode==Config::BENCH_FIXED);
    }
    bool Finish(const char* reason) {
        if(done)return false;
        done = true;
        bool ok = FlushCase();
        if(frames && fclose(frames))ok = false;
        if(summary && fclose(summary))ok = false;
        if(!dir.empty() && !Status(ok ? reason : "write_failed"))ok = false;
        if(!ok)MessageBoxW(nullptr,L"Cannot write benchmark results.",L"Benchmark",MB_ICONERROR);
        else if(IsWindow(window)){
            std::wstring msg = StringUtility::ConvertMultiToWide(reason)+L"  "+dir;
            SetWindowTextW(window,msg.c_str());
            StartupLog::Write("benchmark/ ");
            StartupLog::Write(reason);
            StartupLog::Write("\r\n");
        }
        return false;
    }
    bool Step(EDirectGraphics* graphics) {
        if(dir.empty() && !Open(graphics))return Finish("write_failed");
        if(GetAsyncKeyState(VK_ESCAPE)&0x8000)return Finish("cancelled");
        if(GetForegroundWindow()!=window || IsIconic(window))return Finish("inactive");
        RECT client{};
        GetClientRect(window,&client);
        if(client.right!=640 || client.bottom!=480)return Finish("resolution_changed");
        if(!graphics->IsDeviceReady() || !graphics->PrepareFrame())return Finish("device_lost");
        if(system == NULL){
            if(GetFileAttributesW((PathProperty::GetModuleDirectory()+L"dx12.txt").c_str())!=INVALID_FILE_ATTRIBUTES)
                return Finish("remove_dx12_marker");
            StartCase();
        }
        auto stage = system->GetStageController();
        int frame = int(rows.size())+1;
        int last = warmup+length+(index==Config::CLEAR_SHOTS);
        if(frame==1 || frame%60==0)
            SetWindowTextW(window,StringUtility::Format(L"Benchmark  %s  %s  %d/%d  Esc  |  Results: benchmark/",
                mode==Config::BENCH_FIXED?L"60 FPS":L"Uncapped",
                StringUtility::ConvertMultiToWide(cases[index].name).c_str(),frame,last).c_str());
        if(frame==warmup+1)cpuStart = CpuMs();
        auto begin = Clock();
        stage->Work();
        auto draw = Clock();
        if(!graphics->BeginScene())return Finish("device_lost");
        // The system render path also submits the stage shot and item batches.
        system->RenderScriptObject();
        auto submit = Clock();
        graphics->EndScene();
        auto end = Clock();
        if(!graphics->IsDeviceReady())return Finish("device_lost");
        auto phases = gstd::FpsController::TakeBenchmarkTimes();
        EFpsController::GetInstance()->Wait();
        auto now = Clock();
        if(frame==warmup+length){
            double endCpu = CpuMs();
            cpu = cpuStart < 0 || endCpu < 0 ? -1 : endCpu-cpuStart;
            memory = WorkingSet();
        }
        Row r{};
        r.frame = frame;
        r.shots = int(stage->GetShotManager()->GetShotCountAll());
        r.enemies = int(stage->GetEnemyManager()->GetEnemyCount());
        r.items = int(stage->GetItemManager()->GetItemCount());
        r.score = stage->GetStageInformation()->GetScore();
        auto player = stage->GetPlayerObject();
        if(player==NULL || stage->GetSystemInformation()->IsError())return Finish("stage_failed");
        r.x = int(player->GetX());
        r.y = int(player->GetY());
        r.state = 2166136261u;
        for(int v : {index,frame,r.shots,r.enemies,r.items,int(r.score),r.x,r.y})
            r.state = (r.state ^ unsigned(v))*16777619u;
        r.work = (draw-begin)*scale;
        r.render = (submit-draw)*scale;
        r.present = (end-submit)*scale;
        r.active = (end-begin)*scale;
        r.wait = (now-end)*scale;
        r.interval = (now-previous)*scale;
        previous = now;
        r.scripts = phases.scripts*scale;
        r.objects = phases.objects*scale;
        r.collision = phases.collision*scale;
        r.clear = phases.clear*scale;
        rows.push_back(r);
        // Work() removes inactive/deleted shots before the list size is sampled.
        int expected = frame>length+warmup ? 0 : cases[index].shots;
#ifdef DNH_BENCH_SMOKE
        extern int submittedVertices;
        if(submittedVertices!=6*expected)return Finish("vertex_mismatch");
        submittedVertices = 0;
#endif
        if(r.shots!=expected || r.x!=192 || r.y!=410 || stage->GetStageInformation()->GetCurrentFrame()!=frame)
            return Finish("state_mismatch");
        if(frame!=last)return true;
        stage->CloseScene();
        system = NULL;
        if(selection || index+1==Config::CASE_COUNT)return Finish("complete");
        if(!FlushCase()){
            rows.clear();
            return Finish("write_failed");
        }
        rows.clear();
        cpu = -1;
        memory = 0;
        ++index;
        if(!Status("running"))return Finish("write_failed");
        return true;
    }
};
static std::unique_ptr<Scene> scene;
}
