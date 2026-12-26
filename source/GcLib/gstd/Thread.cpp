#include"Thread.hpp"
#include"GstdUtility.hpp"

using namespace gstd;

//================================================================
//Thread
namespace {
	struct LifecycleLock {
		CRITICAL_SECTION& cs;
		explicit LifecycleLock(CRITICAL_SECTION& section) : cs(section){EnterCriticalSection(&cs);}
		~LifecycleLock(){LeaveCriticalSection(&cs);}
	};
}
Thread::Thread() : hThread_(NULL), idThread_(0), status_(STOP)
{
	InitializeCriticalSection(&lifecycle_);
}
Thread::~Thread()
{
	Stop();
	// Destruction cannot continue if the worker may still use this object.
	if(Join() != WAIT_OBJECT_0)std::terminate();
	DeleteCriticalSection(&lifecycle_);
}
unsigned int __stdcall Thread::_StaticRun(LPVOID data)
{
	Thread* thread = static_cast<Thread*>(data);
	Status expected = STARTING;
	try{
		if(thread->status_.compare_exchange_strong(expected, RUN))thread->_Run();
		thread->status_ = FINISHED;
		return 0;
	}catch(...){
		thread->status_ = FAILED;
		return 1;
	}
}
HANDLE Thread::_CreateWorker()
{
	return (HANDLE)_beginthreadex(NULL, 0, _StaticRun, this, 0, &idThread_);
}
void Thread::Start()
{
	LifecycleLock guard(lifecycle_);
	if(hThread_){
		Stop();
		if(Join() != WAIT_OBJECT_0)throw wexception(L"Cannot join previous worker");
	}
	status_ = STARTING;
	hThread_ = _CreateWorker();
	if(!hThread_){
		idThread_ = 0;
		status_ = CREATE_FAILED;
		throw wexception(L"Cannot create worker thread");
	}
}
void Thread::Stop()
{
	// May be called by the worker while another thread is in Join().
	Status state = status_.load();
	while(state == RUN || state == STARTING){
		if(status_.compare_exchange_weak(state, REQUEST_STOP))break;
	}
}
bool Thread::IsStop()
{
	Status state = GetStatus();
	return state != RUN && state != REQUEST_STOP;
}
DWORD Thread::Join(int mills)
{
	LifecycleLock guard(lifecycle_);
	if(!hThread_)return WAIT_OBJECT_0;
	if(idThread_ == GetCurrentThreadId())return WAIT_FAILED;
	DWORD result = WaitForSingleObject(hThread_, mills);
	if(result == WAIT_OBJECT_0){
		CloseHandle(hThread_);
		hThread_ = NULL;
		idThread_ = 0;
	}
	return result;
}

// Win32 critical sections already maintain recursion and ownership.
CriticalSection::CriticalSection(){InitializeCriticalSection(&cs_);}
CriticalSection::~CriticalSection(){DeleteCriticalSection(&cs_);}
void CriticalSection::Enter(){EnterCriticalSection(&cs_);}
void CriticalSection::Leave(){LeaveCriticalSection(&cs_);}

//================================================================
//ThreadSignal
ThreadSignal::ThreadSignal(bool bManualReset)
{
	BOOL bManual = bManualReset ? TRUE : FALSE;
	hEvent_ = ::CreateEvent( NULL, bManual, FALSE, NULL );
	if(!hEvent_)throw wexception(L"Cannot create worker signal");
}
ThreadSignal::~ThreadSignal()
{
	::CloseHandle(hEvent_);
}
DWORD ThreadSignal::Wait(int mills)
{
	DWORD res = WAIT_OBJECT_0;

	if(hEvent_ != NULL)
	{
		res = ::WaitForSingleObject(hEvent_, mills);
	}

	return res;
}
void ThreadSignal::SetSignal(bool bOn)
{
	if(bOn)
	{
		::SetEvent(hEvent_);
	}
	else
	{
		::ResetEvent(hEvent_);
	}
}
