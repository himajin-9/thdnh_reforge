#ifndef __GSTD_FPSCONTROLLER__
#define __GSTD_FPSCONTROLLER__

#include"GstdConstant.hpp"
#include"SmartPointer.hpp"

namespace gstd
{
	class FpsControlObject;
	/**********************************************************
	//FpsController
	**********************************************************/
	class FpsController
	{
		public:
			enum
			{
				FPS_FAST_MODE = 1200,
			};
		protected:
			int fps_;//設定されているFPS
			bool bUseTimer_;//タイマー制御
			bool bCriticalFrame_;
			bool bFastMode_;

			std::list<ref_count_weak_ptr<FpsControlObject> > listFpsControlObject_;

			LONGLONG frequency_, previous_, sampleStart_;
			double deadline_;
			int lastRate_ = 0;
			HANDLE timer_ = NULL;
			FILE* trace_ = NULL;
			int frames_ = 0, renders_ = 0, overBudget_ = 0;
			double busySum_ = 0, busyMax_ = 0, intervalMax_ = 0;
			float fpsCurrentWork_ = 0, fpsCurrentRender_ = 0;
			LONGLONG _GetTime();
			void _Sleep(double ticks);
			void _Pace(bool automatic, bool enabled, int& skip);
		public:
			// Exclusive CPU wall time per phase. End all scopes before Wait().
			class PhaseScope {
			public:
				enum Phase { Work, Init, Scripts, Objects, Collision, Render, Present, Count };
				explicit PhaseScope(Phase phase);
				~PhaseScope();
				PhaseScope(const PhaseScope&) = delete;
				PhaseScope& operator=(const PhaseScope&) = delete;
				void SwitchTo(Phase phase);
			private:
				Phase phase_;
				PhaseScope* parent_ = nullptr;
				LONGLONG start_ = 0;
			};

			// Optional diagnostics for events on the frame thread.
			struct BenchmarkTimes {
				LONGLONG scripts, objects, collision, clear;
			};
			static void TakePlayPhases(LONGLONG (&ticks)[PhaseScope::Count]);
			static void EnableBenchmark();
			static BenchmarkTimes TakeBenchmarkTimes();

			class TraceScope {
			public:
				enum Event { StageInit, ShotClear, ItemRender, SoundGet, SoundCreate, ScriptLoad, ScriptStart, TextureGet, ScriptWait, ClearEvent, ClearBonus,
					ErrorDialogWait, InactiveWait, StageClose, SoundClear, SceneExit, BossActivate, BossWait, BossRequest };
				explicit TraceScope(Event event);
				~TraceScope();
				TraceScope(const TraceScope&) = delete;
				TraceScope& operator=(const TraceScope&) = delete;
				int targets = 0;
				bool failed = false;
			private:
				Event event_;
				bool active_ = false;
				TraceScope* parent_ = nullptr;
				LONGLONG childTicks_ = 0;
				LONGLONG start_ = 0;
				LONGLONG soundAtStart_ = 0;
			};
			FpsController();
			virtual ~FpsController();
			virtual void SetFps(int fps){fps_ = fps;}
			virtual int GetFps(){return fps_;}
			virtual void SetTimerEnable(bool b){bUseTimer_ = b;}
			
			virtual void Wait() = 0;
			virtual bool IsSkip(){return false;}
			virtual void SetCriticalFrame(){bCriticalFrame_ = true;}
			virtual float GetCurrentFps() = 0;
			virtual float GetCurrentWorkFps(){return GetCurrentFps();}
			virtual float GetCurrentRenderFps(){return GetCurrentFps();}
			bool IsFastMode(){return bFastMode_;}
			void SetFastMode(bool b){bFastMode_ = b;}

			void AddFpsControlObject(ref_count_weak_ptr<FpsControlObject> obj);
			void RemoveFpsControlObject(ref_count_weak_ptr<FpsControlObject> obj);
			int GetControlObjectFps();
	};

	/**********************************************************
	//StaticFpsController
	**********************************************************/
	class StaticFpsController : public FpsController
	{
		enum
		{
			FAST_MODE_SKIP_RATE = 10,
		};
		protected:
			unsigned _SkipCycle() const;
			int rateSkip_ = 0;
			int countSkip_ = 0;
		public:
			StaticFpsController();
			~StaticFpsController();
			
			virtual void Wait();
			virtual bool IsSkip();
			virtual void SetCriticalFrame(){bCriticalFrame_=true;countSkip_=0;}

			void SetSkipRate(int value);
			virtual float GetCurrentFps();
			virtual float GetCurrentWorkFps();
			virtual float GetCurrentRenderFps();
	};

	/**********************************************************
	//AutoSkipFpsController
	**********************************************************/
	class AutoSkipFpsController : public FpsController
	{
		protected:
			int countSkip_ = 0;
		public:
			AutoSkipFpsController();
			~AutoSkipFpsController();

			virtual void Wait();
			virtual bool IsSkip();
			virtual void SetCriticalFrame(){bCriticalFrame_=true;countSkip_=0;}

			virtual float GetCurrentFps(){return GetCurrentWorkFps();}
			float GetCurrentWorkFps(){return fpsCurrentWork_;};
			float GetCurrentRenderFps(){return fpsCurrentRender_;};
	};

	/**********************************************************
	//FpsControlObject
	**********************************************************/
	class FpsControlObject
	{
		public:
			FpsControlObject(){}
			virtual ~FpsControlObject(){}
			virtual int GetFps() = 0;
	};
}

#endif
