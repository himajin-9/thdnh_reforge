#include "PlayProfile.hpp"
#include "GstdUtility.hpp"
#include "IntegerConversion.hpp"
#include"FpsController.hpp"
#include "ScriptApiTiming.hpp"

using namespace gstd;

thread_local PlayProfile::Sample* PlayProfile::current = nullptr;
thread_local bool PlayProfile::requested = false;
thread_local bool PlayProfile::on12 = false;

namespace {
	struct PhaseTimes {
		// Inclusive details of the same frame, separate from the exclusive phase sum.
		LONGLONG dialog = 0, inactive = 0, close = 0, soundClear = 0, exitScene = 0;
		LONGLONG ticks[FpsController::PhaseScope::Count] = {};
	};
	thread_local FpsController::PhaseScope* currentPhase = nullptr;
	struct CallStats {
		int calls = 0;
		LONGLONG maxTicks = 0;
		void Add(LONGLONG ticks){
			++calls;
			maxTicks = (std::max)(maxTicks, ticks);
		}
	};
	struct FrameEvents {
		CallStats loads, starts, dispatch, longestDispatch;
		PhaseTimes frame, peak;
		int bossDepth = 0;
		CallStats bossWaits, bossRequests;
		LONGLONG bossActivate = 0, bossWait = 0, bossRequest = 0;
		int clearDepth = 0, longestTargets = 0;
		LONGLONG clearEvent = 0, clearBonus = 0, longestEvent = 0, longestBonus = 0;
		LONGLONG scriptWait = 0, frameClear = 0, frameCreate = 0;
		LONGLONG peakClear = 0, peakCreate = 0;
		int stages = 0, clears = 0, targets = 0;
		int soundGets = 0, soundFailures = 0, soundCreates = 0;
		LONGLONG initSound = 0, clearSound = 0, createTicks = 0, createMax = 0;
		LONGLONG soundTicks = 0, soundMax = 0;
		LONGLONG initTicks = 0, clearTicks = 0, clearMax = 0, itemMax = 0;
		LONGLONG scriptLoad = 0, scriptStart = 0, textureGet = 0, initOther = 0;
	};
	// Only stage initialization and its timed children join this stack.
	thread_local FpsController::TraceScope* stageScope = nullptr;
	thread_local FrameEvents events;
	thread_local bool tracing = false;
	thread_local bool benchmark = false;
	using ApiTable = ScriptApiTiming::Table;
	struct ApiProfile {
		FILE* file;
		int interval = 0, starts = 0, dispatches = 0;
		ApiTable stage, currentClear, longestClear;

		void Select(){
			ScriptApiTiming::active = dispatches ? &currentClear : starts ? &stage : nullptr;
		}
		explicit ApiProfile(FILE* output) : file(output) {
			fprintf(file, "interval,scope,api,calls,self_ms,max_self_ms\n");
		}
		~ApiProfile(){ fclose(file); }
		void Write(const char* scope, ApiTable& table, double ms){
			for(const auto& row : table){
				const auto& value = row.second;
				fprintf(file, "%d,%s,%s,%lld,%.6f,%.6f\n", interval, scope,
					row.first.c_str(), value.calls, value.total*ms, value.longest*ms);
			}
			table.clear();
		}
		void Flush(double ms){
			++interval;
			Write("stage_start", stage, ms);
			Write("clear_max", longestClear, ms);
			fflush(file);
		}
	};
	thread_local ApiProfile* profile = nullptr;
}

void FpsController::TakePlayPhases(LONGLONG (&ticks)[PhaseScope::Count])
{
	for(int i = 0; i < PhaseScope::Count; ++i)ticks[i] = events.frame.ticks[i];
	events.frame = PhaseTimes();
}

void FpsController::EnableBenchmark()
{
	benchmark = true;
}
FpsController::BenchmarkTimes FpsController::TakeBenchmarkTimes()
{
	auto& ticks = events.frame.ticks;
	BenchmarkTimes result{ticks[PhaseScope::Scripts], ticks[PhaseScope::Objects],
		ticks[PhaseScope::Collision], events.frameClear};
	events = FrameEvents();
	return result;
}

FpsController::PhaseScope::PhaseScope(Phase phase) : phase_(phase)
{
	if(!tracing && !PlayProfile::current)return;
	LARGE_INTEGER now;
	QueryPerformanceCounter(&now);
	parent_ = currentPhase;
	if(parent_)events.frame.ticks[parent_->phase_] += now.QuadPart - parent_->start_;
	currentPhase = this;
	start_ = now.QuadPart;
}
void FpsController::PhaseScope::SwitchTo(Phase phase)
{
	if(currentPhase != this)return;
	LARGE_INTEGER now;
	QueryPerformanceCounter(&now);
	events.frame.ticks[phase_] += now.QuadPart - start_;
	start_ = now.QuadPart;
	phase_ = phase;
}
FpsController::PhaseScope::~PhaseScope()
{
	if(currentPhase != this)return;
	LARGE_INTEGER now;
	QueryPerformanceCounter(&now);
	events.frame.ticks[phase_] += now.QuadPart - start_;
	currentPhase = parent_;
	if(parent_)parent_->start_ = now.QuadPart;
}

FpsController::TraceScope::TraceScope(Event event) : event_(event)
{
	if(PlayProfile::current){
		start_ = PlayProfile::Clock();
		return;
	}
	if(tracing){
		// A nested activation runs inside the outer request or setup.
		if(event == BossActivate)++events.bossDepth;
		if((event == BossWait || event == BossRequest) && events.bossDepth != 1)return;
		const bool stagePart = event == ScriptLoad || event == ScriptStart || event == TextureGet;
		if(stagePart && !stageScope)return;
		if(event == ScriptWait && (!stageScope || stageScope->event_ != ScriptStart))return;
		// A nested clear runs inside its caller's event. Time only the
		// outer dispatch so its nested work is never added twice.
		if((event == ClearEvent || event == ClearBonus) && events.clearDepth != 1)return;
		if(event == ShotClear && ++events.clearDepth == 1){
			events.clearEvent = events.clearBonus = 0;
			events.dispatch = CallStats();
			if(profile)profile->currentClear.clear();
		}
		if(profile && (event == ScriptStart || event == ClearEvent)){
			if(event == ScriptStart)++profile->starts;
			else ++profile->dispatches;
			profile->Select();
		}
		active_ = true;
		if(event == StageInit || stagePart || (event == SoundGet && stageScope)){
			parent_ = stageScope;
			stageScope = this;
		}
		LARGE_INTEGER now;
		QueryPerformanceCounter(&now);
		start_ = now.QuadPart;
		if(event == ShotClear)soundAtStart_ = events.soundTicks;
	}
}
FpsController::TraceScope::~TraceScope()
{
	if(PlayProfile::current && start_){
		auto& sample = *PlayProfile::current;
		sample.details[event_].Add(PlayProfile::Clock() - start_);
		if(event_ == ShotClear)sample.clearTargets += targets;
		if(event_ == SoundGet && failed)++sample.soundFailures;
		return;
	}
	if(stageScope == this)stageScope = parent_;
	if(!active_ || !tracing)return;
	LARGE_INTEGER now;
	QueryPerformanceCounter(&now);
	const LONGLONG elapsed = now.QuadPart - start_;
	// A script can start other scripts and request assets. Attribute each
	// tick to the innermost category, even on early return or exception.
	if(parent_)parent_->childTicks_ += elapsed;
	const LONGLONG own = elapsed - childTicks_;
	if(profile && (event_ == ScriptStart || event_ == ClearEvent)){
		if(event_ == ScriptStart)--profile->starts;
		else --profile->dispatches;
		profile->Select();
	}
	switch(event_){
	case BossActivate:
		if(--events.bossDepth == 0)events.bossActivate += elapsed;
		break;
	case BossWait:
		events.bossWaits.Add(elapsed);
		events.bossWait += elapsed;
		break;
	case BossRequest:
		events.bossRequests.Add(elapsed);
		events.bossRequest += elapsed;
		break;
	case ScriptLoad:
		events.scriptLoad += own;
		events.loads.Add(own);
		break;
	case ScriptWait:
		// Subset of ScriptStart. Keep the existing exclusive breakdown unchanged.
		events.scriptWait += elapsed;
		break;
	case ScriptStart:
		events.scriptStart += own;
		events.starts.Add(own);
		break;
	case TextureGet:
		events.textureGet += own;
		break;
	case StageInit:
		events.initOther += own;
		++events.stages;
		events.initTicks += elapsed;
		break;
	case ClearEvent:
		events.clearEvent += elapsed;
		events.dispatch.Add(elapsed);
		break;
	case ClearBonus:
		events.clearBonus += elapsed;
		break;
	case ShotClear:
		if(--events.clearDepth == 0)events.frameClear += elapsed;
		++events.clears;
		events.clearSound += events.soundTicks - soundAtStart_;
		events.targets += targets;
		events.clearTicks += elapsed;
		if(events.clearDepth == 0 && elapsed > events.clearMax){
			events.clearMax = elapsed;
			events.longestTargets = targets;
			events.longestEvent = events.clearEvent;
			events.longestDispatch = events.dispatch;
			if(profile)profile->longestClear.swap(profile->currentClear);
			events.longestBonus = events.clearBonus;
		}
		break;
	case SoundCreate:
		events.frameCreate += elapsed;
		++events.soundCreates;
		events.createTicks += elapsed;
		events.createMax = (std::max)(events.createMax, elapsed);
		break;
	case SoundGet:
		if(parent_)events.initSound += own;
		++events.soundGets;
		if(failed)++events.soundFailures;
		events.soundTicks += elapsed;
		events.soundMax = (std::max)(events.soundMax, elapsed);
		break;
	case ErrorDialogWait:
		events.frame.dialog += elapsed;
		break;
	case InactiveWait:
		events.frame.inactive += elapsed;
		break;
	case StageClose:
		events.frame.close += elapsed;
		break;
	case SoundClear:
		events.frame.soundClear += elapsed;
		break;
	case SceneExit:
		events.frame.exitScene += elapsed;
		break;
	case ItemRender:
		events.itemMax = (std::max)(events.itemMax, elapsed);
		break;
	}
}

/**********************************************************
//FpsController
**********************************************************/
FpsController::FpsController()
{
	fps_ = 60;
	bUseTimer_ = true;
	::timeBeginPeriod(1);
	bCriticalFrame_ = true;
	bFastMode_ = false;
	LARGE_INTEGER freq;
	QueryPerformanceFrequency(&freq);
	frequency_ = freq.QuadPart;
#ifdef _WIN64
	// CREATE_WAITABLE_TIMER_HIGH_RESOLUTION (Windows 10 1803 and later).
	timer_ = CreateWaitableTimerExW(NULL, NULL, 0x2, TIMER_MODIFY_STATE | SYNCHRONIZE);
#endif
	auto dir = PathProperty::GetModuleDirectory();
	if(!benchmark && !PlayProfile::requested && GetFileAttributesW((dir + L"frame-timing.txt").c_str()) != INVALID_FILE_ATTRIBUTES){
		trace_ = _wfopen((dir + L"frame-timing.csv").c_str(), L"w");
		if(trace_)fprintf(trace_, "target,work_fps,render_fps,active_avg_ms,active_max_ms,interval_max_ms,over_budget,frames,stage_starts,stage_init_ms,clear_calls,clear_targets,clear_ms,item_render_max_ms,sound_gets,sound_failures,sound_ms,sound_max_ms,stage_sound_ms,clear_sound_ms,sound_creates,sound_create_ms,sound_create_max_ms,stage_script_load_ms,stage_script_start_ms,stage_texture_ms,stage_other_ms,clear_max_ms,stage_script_wait_ms,peak_frame_clear_ms,peak_frame_sound_create_ms,clear_max_targets,clear_max_event_ms,clear_max_bonus_ms,peak_frame_work_ms,peak_frame_init_ms,peak_frame_scripts_ms,peak_frame_objects_ms,peak_frame_collision_ms,peak_frame_render_ms,peak_frame_present_ms,peak_frame_other_ms,peak_frame_error_dialog_ms,peak_frame_inactive_ms,peak_frame_stage_close_ms,peak_frame_sound_clear_ms,peak_frame_scene_exit_ms,stage_script_load_calls,stage_script_load_max_ms,stage_script_start_calls,stage_script_start_max_ms,clear_max_event_calls,clear_max_event_single_ms,boss_activate_ms,boss_wait_calls,boss_wait_ms,boss_wait_max_ms,boss_request_calls,boss_request_ms\n");
	}
	events = FrameEvents();
	tracing = benchmark || trace_ != nullptr;
	if(trace_ && GetFileAttributesW((dir + L"script-timing.txt").c_str()) != INVALID_FILE_ATTRIBUTES){
		if(FILE* file = _wfopen((dir + L"script-timing.csv").c_str(), L"w"))
			profile = new ApiProfile(file);
	}
	deadline_ = previous_ = sampleStart_ = _GetTime();
}
FpsController::~FpsController()
{
	tracing = benchmark = false;
	ScriptApiTiming::active = nullptr;
	delete profile;
	profile = nullptr;
	if(trace_)fclose(trace_);
	if(timer_)CloseHandle(timer_);
	::timeEndPeriod(1);
}
LONGLONG FpsController::_GetTime()
{
	LARGE_INTEGER counter;
	QueryPerformanceCounter(&counter);
	return counter.QuadPart;
}
void FpsController::_Sleep(double ticks)
{
	if(ticks <= 0)return;
	LARGE_INTEGER due;
	due.QuadPart = -gstd::ClampInt64(ceil(ticks * 10000000.0 / frequency_));
	if(timer_ && SetWaitableTimer(timer_, &due, 0, NULL, NULL, FALSE)){
		if(WaitForSingleObject(timer_, INFINITE) == WAIT_OBJECT_0)return;
	}
	::Sleep((DWORD)ceil(ticks * 1000.0 / frequency_));
}

void FpsController::_Pace(bool automatic, bool enabled, int& skip)
{
	const int rate = bFastMode_ ? (int)FPS_FAST_MODE : (std::max)(1, GetControlObjectFps());
	const double period = (double)frequency_ / rate;
	const LONGLONG before = _GetTime();
	const double active = double(before - previous_);
	const bool rendered = !IsSkip();
	if(bCriticalFrame_ || rate != lastRate_)deadline_ = previous_;
	lastRate_ = rate;
	deadline_ += period;
	if(automatic){
		if(skip > 0)--skip;
		else if(!bCriticalFrame_ && active >= period)
			skip = (int)(std::min)(19.0, floor(active / period));
	}
	// Compensate wake-up jitter, but never replay a backlog after a stall.
	if(!enabled || (automatic && !rendered))deadline_ = before;
	else if(deadline_ > before)_Sleep(deadline_ - before);
	const LONGLONG now = _GetTime();
	if(auto* sample = PlayProfile::current){
		sample->rate = enabled ? rate : 0;
		sample->wait = now - before;
	}
	if(now - deadline_ >= period)deadline_ = now;

	++frames_;
	if(rendered)++renders_;
	if(active > period)++overBudget_;
	busySum_ += active;
	if(trace_){
		if(active > busyMax_){
			events.peak = events.frame;
			events.peakClear = events.frameClear;
			events.peakCreate = events.frameCreate;
		}
		events.frame = PhaseTimes();
		events.frameClear = events.frameCreate = 0;
	}
	busyMax_ = (std::max)(busyMax_, active);
	intervalMax_ = (std::max)(intervalMax_, double(now - previous_));
	previous_ = now;
	bCriticalFrame_ = false;
	if(now - sampleStart_ < frequency_)return;

	const double seconds = double(now - sampleStart_) / frequency_;
	fpsCurrentWork_ = float(frames_ / seconds);
	fpsCurrentRender_ = float(renders_ / seconds);
	if(trace_){
		const double ms = 1000.0 / frequency_;
		fprintf(trace_, "%d,%.3f,%.3f,%.3f,%.3f,%.3f,%d,%d,%d,%.3f,%d,%d,%.3f,%.3f,%d,%d,%.3f,%.3f,%.3f,%.3f,%d,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%.3f,%d,%.3f,%.3f", rate,
			fpsCurrentWork_, fpsCurrentRender_, busySum_*ms/frames_, busyMax_*ms,
			intervalMax_*ms, overBudget_, frames_, events.stages, events.initTicks*ms,
			events.clears, events.targets, events.clearTicks*ms, events.itemMax*ms,
			events.soundGets, events.soundFailures, events.soundTicks*ms, events.soundMax*ms,
			events.initSound*ms, events.clearSound*ms, events.soundCreates,
			events.createTicks*ms, events.createMax*ms,
			events.scriptLoad*ms, events.scriptStart*ms, events.textureGet*ms,
			events.initOther*ms, events.clearMax*ms, events.scriptWait*ms,
			events.peakClear*ms, events.peakCreate*ms,
			events.longestTargets, events.longestEvent*ms, events.longestBonus*ms);
		double other = busyMax_;
		for(auto ticks : events.peak.ticks){
			fprintf(trace_, ",%.3f", ticks*ms);
			other -= ticks;
		}
		fprintf(trace_, ",%.3f,%.3f,%.3f,%.3f,%.3f,%.3f", other*ms,
			events.peak.dialog*ms, events.peak.inactive*ms, events.peak.close*ms,
			events.peak.soundClear*ms, events.peak.exitScene*ms);
		fprintf(trace_, ",%d,%.3f,%d,%.3f,%d,%.3f",
			events.loads.calls, events.loads.maxTicks*ms,
			events.starts.calls, events.starts.maxTicks*ms,
			events.longestDispatch.calls, events.longestDispatch.maxTicks*ms);
		fprintf(trace_, ",%.3f,%d,%.3f,%.3f,%d,%.3f\n",
			events.bossActivate*ms, events.bossWaits.calls, events.bossWait*ms,
			events.bossWaits.maxTicks*ms, events.bossRequests.calls, events.bossRequest*ms);
		if(profile)profile->Flush(ms);
		events = FrameEvents();
		fflush(trace_);
	}
	frames_ = renders_ = overBudget_ = 0;
	busySum_ = busyMax_ = intervalMax_ = 0;
	sampleStart_ = now;
}
void FpsController::AddFpsControlObject(ref_count_weak_ptr<FpsControlObject> obj)
{
	listFpsControlObject_.push_back(obj);
}
void FpsController::RemoveFpsControlObject(ref_count_weak_ptr<FpsControlObject> obj)
{
	std::list<ref_count_weak_ptr<FpsControlObject> >::iterator itr = listFpsControlObject_.begin();;
	for(; itr != listFpsControlObject_.end(); itr++)
	{
		ref_count_weak_ptr<FpsControlObject> tObj = (*itr);
		if(obj.GetPointer() == tObj.GetPointer())
		{
			listFpsControlObject_.erase(itr);
			break;
		}
	}
}
int FpsController::GetControlObjectFps()
{
	int res = fps_;
	std::list<ref_count_weak_ptr<FpsControlObject> >::iterator itr = listFpsControlObject_.begin();;
	for(; itr != listFpsControlObject_.end(); )
	{
		ref_count_weak_ptr<FpsControlObject> obj = (*itr);
		if(obj.IsExists())
		{
			int fps = obj->GetFps();
			res = (std::min)(res, fps);
			itr++;
		}
		else
			itr = listFpsControlObject_.erase(itr);
	}
	return res;
}

/**********************************************************
//StaticFpsController
**********************************************************/
StaticFpsController::StaticFpsController()
{
	fpsCurrentWork_ = fpsCurrentRender_ = 60;
}
StaticFpsController::~StaticFpsController() = default;
unsigned StaticFpsController::_SkipCycle() const
{
	// One rendered frame plus the skipped frames, even for INT_MAX.
	return static_cast<unsigned>(bFastMode_ ? FAST_MODE_SKIP_RATE : rateSkip_) + 1u;
}
void StaticFpsController::Wait()
{
	_Pace(false, bUseTimer_ || rateSkip_ != 0, countSkip_);
	countSkip_ = static_cast<int>((static_cast<unsigned>(countSkip_) + 1u) % _SkipCycle());
}
bool StaticFpsController::IsSkip()
{
	return !bCriticalFrame_ && countSkip_ != 0 && static_cast<unsigned>(countSkip_) % _SkipCycle() != 0;
}
void StaticFpsController::SetSkipRate(int value)
{
	rateSkip_ = (std::max)(0, value);
	countSkip_ = 0;
}
float StaticFpsController::GetCurrentFps()
{
	return fpsCurrentRender_;
}
float StaticFpsController::GetCurrentWorkFps()
{
	return fpsCurrentWork_;
}
float StaticFpsController::GetCurrentRenderFps()
{
	return fpsCurrentRender_;
}

/**********************************************************
//AutoSkipFpsController
**********************************************************/
AutoSkipFpsController::AutoSkipFpsController() = default;
AutoSkipFpsController::~AutoSkipFpsController() = default;
void AutoSkipFpsController::Wait()
{
	_Pace(true, bUseTimer_, countSkip_);
}
bool AutoSkipFpsController::IsSkip()
{
	return countSkip_ > 0 ;
}
