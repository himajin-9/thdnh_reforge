#pragma once
#include "FpsController.hpp"

// Only the frame thread installs a sample. Worker time is deliberately unavailable.
namespace PlayProfile {
    inline LONGLONG Clock() {
        LARGE_INTEGER q;
        QueryPerformanceCounter(&q);
        return q.QuadPart;
    }
    // The first columns use the existing TraceScope event indices.
    using Trace = gstd::FpsController::TraceScope;
    enum Detail {
        Include = Trace::BossRequest + 1, Compile, Parse, Notify, Spawn, ShotCleanup, ShotRender, LaserRender,
        PackageWork, OtherRender,
        ShaderSetFile, ShaderPath, ShaderHandleHit, ShaderDataHit, ShaderDataMiss,
        ShaderRead, ShaderCreate, ShaderApply, ShaderRestore,
        CommonLoad, CommonRead, CommonDecode, CommonReplace, CommonSave, CommonEncode, CommonWrite,
        ReplaySave, DetailCount
    };
    struct Metric {
        int calls = 0;
        LONGLONG total = 0, longest = 0;
        void Add(LONGLONG ticks) {
            ++calls;
            total += ticks;
            if(ticks > longest)longest = ticks;
        }
    };
    struct Sample {
        const char* scene = "menu";
        bool newWork = false;
        int closingStage = -1, stage = -1, stageFrame = -1, replay = -1, package = -1;
        bool updated = false, rendered = false, retry = false, lost = false;
        int rate = 0;
        LONGLONG wait = 0, shots = -1, enemies = -1, items = -1;
        LONGLONG vertices = 0, draws = 0, clearTargets = 0, soundFailures = 0;
        Metric details[DetailCount];
    };
    extern thread_local Sample* current;
    extern thread_local bool requested, on12;

    struct Scope {
        Detail detail;
        LONGLONG start;
        explicit Scope(Detail d) : detail(d), start(current ? Clock() : 0) {}
        ~Scope() {
            if(current && start)current->details[detail].Add(Clock() - start);
        }
        Scope(const Scope&) = delete;
        Scope& operator=(const Scope&) = delete;
    };
}
