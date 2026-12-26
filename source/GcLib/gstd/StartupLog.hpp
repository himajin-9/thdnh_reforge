#pragma once
#include "../../Reforge.h"
#include <windows.h>
#include <cstdio>
#include <cwchar>
#include <csignal>

// One short local log per executable. No device names or user paths are recorded.
namespace StartupLog {
	// Thread-local literals only. A nested operation restores its caller on return.
	inline const char*& CurrentOperation()
	{
		static thread_local const char* name = nullptr;
		return name;
	}
	struct Operation {
		const char* previous;
		explicit Operation(const char* name) : previous(CurrentOperation()) { CurrentOperation() = name; }
		~Operation() { CurrentOperation() = previous; }
	};
	inline HANDLE& File()
	{
		static HANDLE file = INVALID_HANDLE_VALUE;
		return file;
	}
	inline void Write(const char* message)
	{
		DWORD written;
		if(File() != INVALID_HANDLE_VALUE)
			WriteFile(File(), message, lstrlenA(message), &written, NULL);
	}
	inline void WriteOperation()
	{
		if(CurrentOperation()){
			Write("operation=");
			Write(CurrentOperation());
			Write("\r\n");
		}
	}
	struct Context {
		const char* phase;
		int frame;
		const char* api;
		int line;
	};
	inline Context& Current()
	{
		static thread_local Context context = {nullptr, -1, nullptr, -1};
		return context;
	}
	struct StageScope {
		Context previous;
		StageScope(const char* phase, int frame) : previous(Current())
		{
			Current() = {phase, frame, nullptr, -1};
		}
		~StageScope() { Current() = previous; }
	};
	// The engine owns the registered function name for the duration of the call.
	struct NativeCall {
		const char* previous;
		int line;
		NativeCall(const char* name, int sourceLine) : previous(Current().api), line(Current().line)
		{
			Current().api = name;
			Current().line = sourceLine;
		}
		~NativeCall() { Current().api = previous; Current().line = line; }
	};
	inline void Detail(const char* kind, int originalLine = -1, const char* types = "")
	{
		if(File() == INVALID_HANDLE_VALUE)return;
		SYSTEMTIME time;
		GetLocalTime(&time);
		const Context& ctx = Current();
		char message[512];
		std::snprintf(message, sizeof(message),
			"%02u:%02u:%02u.%03u error=%s thread=%lu phase=%s frame=%d operation=%s api=%.80s vm_line=%d source_line=%d%s\r\n",
			time.wHour, time.wMinute, time.wSecond, time.wMilliseconds, kind, GetCurrentThreadId(),
			ctx.phase ? ctx.phase : "-", ctx.frame, CurrentOperation() ? CurrentOperation() : "-",
			ctx.api ? ctx.api : "-", ctx.line, originalLine, types);
		Write(message);
	}
	inline const char* Description(DWORD code)
	{
		switch(code){
		case EXCEPTION_ACCESS_VIOLATION: return "access violation";
		case EXCEPTION_IN_PAGE_ERROR: return "in-page I/O error";
		case EXCEPTION_ILLEGAL_INSTRUCTION: return "illegal instruction";
		case EXCEPTION_INT_DIVIDE_BY_ZERO: return "integer division by zero";
		case EXCEPTION_INT_OVERFLOW: return "integer overflow";
		case EXCEPTION_FLT_DIVIDE_BY_ZERO: return "floating-point division by zero";
		case EXCEPTION_FLT_INVALID_OPERATION: return "invalid floating-point operation";
		case EXCEPTION_FLT_OVERFLOW: return "floating-point overflow";
		case EXCEPTION_STACK_OVERFLOW: return "stack overflow";
		case 0xC0000374: return "heap corruption";
		case 0xC0000409: return "fail fast";
		case 0xE06D7363: return "Microsoft C++ exception";
		default: return "unknown exception";
		}
	}
	inline LONG WINAPI Crash(EXCEPTION_POINTERS* info)
	{
		EXCEPTION_RECORD* record = info->ExceptionRecord;
		MEMORY_BASIC_INFORMATION region = {};
		VirtualQuery(record->ExceptionAddress, &region, sizeof(region));
		char message[128];
		std::snprintf(message, sizeof(message), "exception=%08lX module=%s offset=%llX\r\n",
			record->ExceptionCode, region.AllocationBase == GetModuleHandleW(NULL) ? "exe" : "external",
			static_cast<unsigned long long>(reinterpret_cast<ULONG_PTR>(record->ExceptionAddress)
				- reinterpret_cast<ULONG_PTR>(region.AllocationBase)));
		Write(message);
		// Save the fault location before consulting any interpreter state.
		std::snprintf(message, sizeof(message), "reason=%s\r\n", Description(record->ExceptionCode));
		Write(message);
		if((record->ExceptionCode == EXCEPTION_ACCESS_VIOLATION || record->ExceptionCode == EXCEPTION_IN_PAGE_ERROR)
			&& record->NumberParameters >= 2){
			ULONG_PTR mode = record->ExceptionInformation[0];
			std::snprintf(message, sizeof(message), "access=%s address=%016llX\r\n",
				mode == 0 ? "read" : mode == 1 ? "write" : mode == 8 ? "execute" : "unknown",
				static_cast<unsigned long long>(record->ExceptionInformation[1]));
			Write(message);
		}
		Detail("unhandled");
		return EXCEPTION_CONTINUE_SEARCH;
	}
	inline void Abort(int)
	{
		Detail("abort");
		void* stack[40];
		USHORT count = CaptureStackBackTrace(0, 40, stack, NULL);
		Write("abort exe offsets:");
		for(USHORT i = 0; i < count; ++i)
		{
			MEMORY_BASIC_INFORMATION region = {};
			VirtualQuery(stack[i], &region, sizeof(region));
			if(region.AllocationBase != GetModuleHandleW(NULL))continue;
			char address[24];
			std::snprintf(address, sizeof(address), " %llX",
				static_cast<unsigned long long>(reinterpret_cast<ULONG_PTR>(stack[i])
					- reinterpret_cast<ULONG_PTR>(region.AllocationBase)));
			Write(address);
		}
		Write("\r\n");
	}
	inline void Start()
	{
		wchar_t path[MAX_PATH + 32] = {};
		DWORD length = GetModuleFileNameW(NULL, path, MAX_PATH);
		if(!length || length >= MAX_PATH)return;
		std::wcscpy(path + length, L".startup.log");
		File() = CreateFileW(path, GENERIC_WRITE, FILE_SHARE_READ, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
		if(File() == INVALID_HANDLE_VALUE)return;
		SetUnhandledExceptionFilter(Crash);
		std::signal(SIGABRT, Abort);
		Write("win11-x64 start\r\nproduct=" REFORGE_ID "\r\ncommit=" REFORGE_COMMIT_LOG "\r\n");
	}
}
