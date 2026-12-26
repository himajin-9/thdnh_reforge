#pragma once
#include "../../Reforge.h"
#include "../../GcLib/gstd/PlayProfile.hpp"
#include "../../GcLib/gstd/StartupLog.hpp"
#include "../../GcLib/gstd/ScriptApiTiming.hpp"
#include <exception>
#include <memory>

namespace PlayProfile {
using Phase = gstd::FpsController::PhaseScope;
struct Row : Sample {
    LONGLONG phases[Phase::Count] = {};
    LONGLONG elapsed = 0, interval = -1, output = 0;
    unsigned workId = 0, beforeAttempt = 0, id = 0, update = 0, render = 0, attempt = 0;
};

class Session {
    static constexpr unsigned limit = 216000;
    static constexpr unsigned batch = 64;
    static constexpr unsigned apiLimit = 1000000;
    static constexpr unsigned apiReserve = 50000;
    using Timing = gstd::ScriptApiTiming;
    std::unique_ptr<Timing::Frame[]> details;
    FILE* api = nullptr;
    unsigned apiRows = 0;
    unsigned long long apiDropped = 0;
    Row rows[batch];
    unsigned works = 0, used = 0, count = 0, updates = 0, renders = 0, attempts = 0;
    unsigned long long dropped = 0;
    LONGLONG start = 0, previous = 0, output = 0, frequency = 0;
    FILE *frames = nullptr, *events = nullptr;
    std::wstring directory;
    bool failed = false, interrupted = false;

    static bool Close(FILE*& file) {
        if(!file)return true;
        bool ok = !ferror(file);
        int result = fclose(file);
        file = nullptr;
        return ok && !result;
    }
    FILE* Open(const wchar_t* leaf) const {
        return _wfopen((directory + leaf).c_str(), L"wb");
    }
    bool Status(const char* state) const {
        FILE* file = Open(L"status.tmp");
        if(!file)return false;
        fprintf(file, "%s\nframes=%u\ndropped=%llu\n", state, count, dropped);
        if(details)fprintf(file,"api_rows=%u\napi_dropped=%llu\n",apiRows,apiDropped);
        return Close(file) && MoveFileExW((directory + L"status.tmp").c_str(),
            (directory + L"status.txt").c_str(), MOVEFILE_REPLACE_EXISTING);
    }
    bool Settings(DnhConfiguration* config, EDirectGraphics* graphics, const char* id) {
        char sha[42] = "unknown";
        if(auto src = _wfopen((PathProperty::GetModuleDirectory()+L"source-commit.txt").c_str(), L"r")){
            if(!fgets(sha, sizeof(sha), src) || strspn(sha,"0123456789abcdefABCDEF") != 40 ||
                (sha[40] && sha[40] != '\n'))strcpy(sha,"unknown");
            else sha[40] = 0;
            fclose(src);
        }
        D3DADAPTER_IDENTIFIER9 gpu{};
        IDirect3D9* d3d = nullptr;
        if(SUCCEEDED(graphics->GetDevice()->GetDirect3D(&d3d))){
            d3d->GetAdapterIdentifier(D3DADAPTER_DEFAULT,0,&gpu);
            d3d->Release();
        }
        SYSTEM_INFO cpu{};
        GetNativeSystemInfo(&cpu);
        OSVERSIONINFOW os{};
        os.dwOSVersionInfoSize = sizeof(os);
        auto version = reinterpret_cast<LONG(WINAPI*)(OSVERSIONINFOW*)>(
            GetProcAddress(GetModuleHandleW(L"ntdll.dll"),"RtlGetVersion"));
        if(version)version(&os);
        bool windowed = graphics->GetScreenMode() == DirectGraphics::SCREENMODE_WINDOW;
        auto params = windowed ? graphics->GetWindowPresentParameter() : graphics->GetFullScreenPresentParameter();
        FILE* file = Open(L"settings.txt");
        if(!file)return false;
        fprintf(file, "schema=play-1\nproduct=" REFORGE_ID "\nsession=%s\nsource=%s\nlevel=%s\nqpc_hz=%lld\nlimit=%u\n"
            "os_build=%lu\nlogical_processors=%lu\ngpu_pci=%04lx:%04lx\ndriver=%lld\n"
            "resolution=%dx%d\nrenderer=%s-%s\nvsync=%s\nfps_type=%d\ntarget=per_frame\n"
            "input=normal_or_replay\nseed=unchanged\ngpu_time=unavailable\nworker_time=unavailable\n",
            id,sha,details?"api":"basic",frequency,limit,os.dwBuildNumber,cpu.dwNumberOfProcessors,
            gpu.VendorId,gpu.DeviceId,gpu.DriverVersion.QuadPart,config->GetScreenWidth(),config->GetScreenHeight(),
            on12?"D3D9On12":"D3D9",windowed?"windowed":"fullscreen",params.PresentationInterval==D3DPRESENT_INTERVAL_IMMEDIATE?
            "immediate":"device_default",config->GetFpsType());
        if(details)fprintf(file,"api_reserve_rows=%u\napi_reserve_min_ms=16\n",apiReserve);
        return Close(file);
    }
    void WriteApi(unsigned id, const char* name, const Timing::Entry& entry) {
        if(!entry.calls)return;
        if(apiRows >= apiLimit){ ++apiDropped; return; }
        ++apiRows;
        fprintf(api,"%u,%s,%lld,%lld,%lld,%lld,%d\n",id,name,entry.calls,entry.total,
            entry.longest,entry.inclusive,entry.peakLine);
    }
    void Flush() {
        static const char* names[] = {
            "stage_init","shot_clear","item_render","sound_get","sound_create","script_load","script_start",
            "texture_get","script_wait","clear_event","clear_bonus","error_dialog","inactive",
            "stage_close","sound_clear","scene_exit","boss_activate","boss_wait","boss_request",
            "include","compile","parse","notify","normal_shot_create","shot_cleanup","shot_render",
            "laser_render","package_work","other_render",
            "shader_set_file","shader_path","shader_handle_hit","shader_data_hit","shader_data_miss",
            "shader_read","shader_create","shader_apply","shader_restore",
            "common_load","common_read","common_decode","common_replace","common_save","common_encode",
            "common_write","replay_save"
        };
        static_assert(sizeof(names)/sizeof(*names) == DetailCount, "profile schema");
        for(unsigned i = 0; i < used; ++i){
            const auto& r = rows[i];
            const char* scene = r.lost ? "device_lost" : r.retry ? "retry" :
                r.details[Trace::StageInit].calls ? "load" :
                r.details[Trace::StageClose].calls || r.details[Trace::SceneExit].calls ? "exit" : r.scene;
            fprintf(frames,"%u,%u,%u,%u,%s,%d,%d,%d,%d,%d,%lld,%lld,%lld,%lld",
                r.id,r.update,r.render,r.attempt,scene,r.stage,r.stageFrame,r.package,r.replay,r.rate,
                r.elapsed-r.wait,r.wait,r.interval,r.output);
            for(auto ticks : r.phases)fprintf(frames,",%lld",ticks);
            const double budget = r.rate ? double(frequency) / r.rate : 0;
            const int activeOver = r.updated && r.rate > 0 ? int(r.elapsed-r.wait > budget) : -1;
            const int intervalOver = r.updated && r.rate > 0 && r.interval >= 0 ? int(r.interval > budget) : -1;
            fprintf(frames,",%lld,%lld,%lld,%lld,%lld,%u,%u,%d,%d,%d,%lld,%lld\n",r.shots,r.enemies,r.items,
                r.vertices,r.draws,r.workId,r.beforeAttempt,r.closingStage,activeOver,intervalOver,r.clearTargets,r.soundFailures);
            if(details){
                auto& d = details[i];
                // Keep room for late stalls, including package work without a frame budget.
                // Filter at flush time so waits and CSV output do not qualify as active work.
                if(apiRows >= apiLimit - apiReserve && apiRows < apiLimit &&
                   r.elapsed - r.wait < frequency * 0.016){
                    apiDropped += d.size + (d.vm.calls != 0) + (d.overflow.calls != 0);
                }else{
                    WriteApi(r.id,"_vm",d.vm);
                    WriteApi(r.id,"_other",d.overflow);
                    for(unsigned j = 0; j < d.size; ++j){
                        const auto& slot = d.slots[d.used[j]];
                        WriteApi(r.id,slot.name,slot.data);
                    }
                }
                d.Reset();
            }
            for(int k = 0; k < DetailCount; ++k){
                auto& m = r.details[k];
                if(m.calls)fprintf(events,"%u,%s,%d,%lld,%lld\n",r.id,names[k],m.calls,m.total,m.longest);
            }
        }
        if(fflush(frames) || fflush(events) || ferror(frames) || ferror(events) || (api && (fflush(api) || ferror(api)))){
            failed = true;
            StartupLog::Write("profiling write failed, capture stopped\r\n");
        }
        used = 0;
    }
public:
    ~Session() { Close(frames); Close(events); Close(api); }
    bool Start(DnhConfiguration* config, EDirectGraphics* graphics) {
        LARGE_INTEGER hz;
        if(!QueryPerformanceFrequency(&hz))return false;
        frequency = hz.QuadPart;
        auto root = PathProperty::GetModuleDirectory()+L"profiling/";
        if(!CreateDirectoryW(root.c_str(), nullptr) && GetLastError()!=ERROR_ALREADY_EXISTS)return false;
        SYSTEMTIME t;
        GetLocalTime(&t);
        char id[64];
        snprintf(id,sizeof(id),"%04u%02u%02u-%02u%02u%02u-%03u-%lu",t.wYear,t.wMonth,t.wDay,
            t.wHour,t.wMinute,t.wSecond,t.wMilliseconds,GetCurrentProcessId());
        directory = root + std::wstring(id,id+strlen(id));
        if(!CreateDirectoryW(directory.c_str(),nullptr))return false;
        directory += L"/";
        StartupLog::Write("profiling/");
        StartupLog::Write(id);
        StartupLog::Write("\r\n");
        if(config->PlayProfile() == 2)details.reset(new Timing::Frame[batch]);
        if(!Status("running"))return false;
        frames = Open(L"frames.csv");
        events = Open(L"events.csv");
        if(details)api = Open(L"api.csv");
        if(!frames || !events || (details && !api) || !Settings(config,graphics,id)){
            Status("failed");
            return false;
        }
        fprintf(frames,"frame,update,render,attempt,scene,stage,stage_frame,package,replay,target_fps,"
            "active,wait,interval,previous_output,work,init,scripts,objects,collision,render_cpu,present,"
            "shots,enemies,items,batch_vertices,batch_draws,work_id,attempt_before,closing_stage,active_over,interval_over,clear_targets,sound_failures\n");
        if(api)fprintf(api,"frame,api,calls,self,max_self,inclusive,peak_vm_line\n");
        fprintf(events,"frame,event,calls,inclusive,max_inclusive\n");
        Flush();
        if(failed)Status("failed");
        return !failed;
    }
    void Begin(const char* scene) {
        if(failed || count >= limit){
            if(!failed && !dropped)StartupLog::Write("profiling frame limit reached\r\n");
            ++dropped;
            return;
        }
        auto& r = rows[used];
        r = Row{};
        r.scene = scene;
        if(details && apiRows < apiLimit)Timing::detail = &details[used];
        current = &r;
        start = Clock();
    }
    void End(bool abnormal) {
        if(abnormal)interrupted = true;
        if(!current)return;
        if(details){
            if(!Timing::detail)++apiDropped;
            Timing::detail = nullptr;
        }
        current = nullptr;
        auto end = Clock();
        auto& r = rows[used++];
        r.id = ++count;
        if(r.updated)r.update = ++updates;
        if(r.rendered)r.render = ++renders;
        if(r.newWork)++works;
        r.workId = works;
        r.beforeAttempt = attempts;
        attempts += r.details[Trace::StageInit].calls;
        r.attempt = attempts;
        r.elapsed = end - start;
        if(previous)r.interval = end - previous;
        previous = end;
        r.output = output;
        output = 0;
        gstd::FpsController::TakePlayPhases(r.phases);
        if(used == sizeof(rows)/sizeof(*rows) || count == limit){
            Flush();
            output = Clock() - end;
        }
    }
    void Finish() {
        if(used)Flush();
        if(!Close(frames))failed = true;
        if(!Close(events))failed = true;
        if(!Close(api))failed = true;
        if(!Status(failed ? "failed" : interrupted ? "interrupted" : (dropped || apiDropped) ? "limited" : "complete") || failed)
            StartupLog::Write("profiling save failed\r\n");
    }
};

extern std::unique_ptr<Session> session;
inline void Start(DnhConfiguration* config, EDirectGraphics* graphics) noexcept {
    try {
        auto candidate = std::make_unique<Session>();
        if(candidate->Start(config,graphics)){
            session = std::move(candidate);
            return;
        }
    } catch(...) {}
    StartupLog::Write("profiling unavailable, continuing without capture\r\n");
}
struct Frame {
    explicit Frame(const char* scene) { if(session)session->Begin(scene); }
    ~Frame() { if(session)session->End(std::uncaught_exceptions() != 0); }
};
inline void Finish() noexcept {
    try { if(session)session->Finish(); }
    catch(...) { StartupLog::Write("profiling status unavailable\r\n"); }
    session.reset();
}
}
