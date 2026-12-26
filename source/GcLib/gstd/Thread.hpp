#ifndef __GSTD_THREAD__
#define __GSTD_THREAD__

#include"GstdConstant.hpp"
#include <atomic>

namespace gstd
{
	//================================================================
	//Thread
	class Thread
	{
		public:
			enum Status
			{
				STARTING, RUN,//â“ì≠íÜ
				STOP, FINISHED, FAILED, CREATE_FAILED,//í‚é~íÜ
				REQUEST_STOP,//í‚é~óvãÅíÜ 
			};
		private:
			static unsigned int __stdcall _StaticRun(LPVOID data);
		protected:
			HANDLE hThread_;
			unsigned int idThread_;
			std::atomic<Status> status_;
			CRITICAL_SECTION lifecycle_;
			virtual HANDLE _CreateWorker();
			virtual void _Run() = 0;

		public:
			Thread();
			virtual ~Thread();
			virtual void Start();
			virtual void Stop();
			bool IsStop();
			DWORD Join(int mills=INFINITE);
			
			Status GetStatus(){
				Status state = status_.load();
				return state == STARTING ? RUN : state;
			}
			Thread(const Thread&) = delete;
			Thread& operator=(const Thread&) = delete;
	};

	//================================================================
	//CriticalSection
	class CriticalSection
	{
			CRITICAL_SECTION cs_;
			public:
			CriticalSection();
			~CriticalSection();
			void Enter();
			void Leave();
	};

	//================================================================
	//Lock
	class Lock
	{
		protected:
			CriticalSection* cs_;
		public:
			Lock(CriticalSection &cs){cs_ = &cs; cs_->Enter();}
			virtual ~Lock(){cs_->Leave();}
	};

	//================================================================
	//ThreadSignal
	class ThreadSignal
	{
			HANDLE hEvent_;
		public:
			ThreadSignal(bool bManualReset = false);
			virtual ~ThreadSignal();
			DWORD Wait(int mills=INFINITE);
			void SetSignal(bool bOn = true);
	};
}

#endif
