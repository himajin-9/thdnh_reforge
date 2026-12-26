#pragma once
#include "GstdConstant.hpp"

namespace gstd {
	// FindFirstFile handles require FindClose even on cancellation or exceptions.
	class FileSearch final
	{
		HANDLE handle_;
	public:
		FileSearch(const wchar_t* pattern, WIN32_FIND_DATAW& first)
			: handle_(::FindFirstFileW(pattern, &first)) {}
		FileSearch(const FileSearch&) = delete;
		FileSearch& operator=(const FileSearch&) = delete;
		~FileSearch()
		{
			if(valid())::FindClose(handle_);
		}
		bool valid() const { return handle_ != INVALID_HANDLE_VALUE; }
		bool next(WIN32_FIND_DATAW& entry)
		{
			return valid() && ::FindNextFileW(handle_, &entry) != FALSE;
		}
	};
}
