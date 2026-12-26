#pragma once
#include "File.hpp"

namespace gstd
{
	// A record or archive is published only after every write and the flush have succeeded.
	// Keep the temporary file beside the destination so the rename cannot cross volumes.
	class PendingRecordFile final : public Writer
	{
		std::wstring destination_;
		std::wstring temporary_;
		HANDLE handle_ = INVALID_HANDLE_VALUE;
		bool failed_ = false;

		static void Fail(const wchar_t* operation, DWORD error)
		{
			throw wexception(std::wstring(operation) + L" (Win32 " + std::to_wstring(error) + L")");
		}

	public:
		PendingRecordFile(const PendingRecordFile&) = delete;
		PendingRecordFile& operator=(const PendingRecordFile&) = delete;

		explicit PendingRecordFile(const std::wstring& path, bool readBack = false)
		{
			DWORD size = GetFullPathNameW(path.c_str(), 0, NULL, NULL);
			if(!size)Fail(L"Resolve save path", GetLastError());
			std::vector<wchar_t> full(size);
			wchar_t* name = NULL;
			DWORD length = GetFullPathNameW(path.c_str(), size, full.data(), &name);
			if(!length || length >= size || !name)throw wexception(L"Invalid save path");
			destination_.assign(full.data(), length);
			const DWORD attr = GetFileAttributesW(destination_.c_str());
			if(attr != INVALID_FILE_ATTRIBUTES && (attr & (FILE_ATTRIBUTE_DIRECTORY |
				FILE_ATTRIBUTE_READONLY | FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM | FILE_ATTRIBUTE_REPARSE_POINT)))
				throw wexception(L"Cannot replace protected save destination");

			const std::wstring prefix = std::wstring(full.data(), name) + L"~dnh-" +
				std::to_wstring(GetCurrentProcessId()) + L"-";
			static volatile LONG serial = 0;
			for(int attempt = 0; attempt < 64; ++attempt)
			{
				temporary_ = prefix + std::to_wstring(InterlockedIncrement(&serial)) + L".tmp";
				if(_wcsicmp(temporary_.c_str(), destination_.c_str()) == 0)continue;
				handle_ = CreateFileW(temporary_.c_str(), GENERIC_WRITE | (readBack ? GENERIC_READ : 0), 0, NULL, CREATE_NEW,
					FILE_ATTRIBUTE_NORMAL, NULL);
				if(handle_ != INVALID_HANDLE_VALUE)return;
				const DWORD error = GetLastError();
				if(error != ERROR_FILE_EXISTS && error != ERROR_ALREADY_EXISTS)Fail(L"Create temporary save", error);
			}
			throw wexception(L"No available temporary save name");
		}

		~PendingRecordFile() override
		{
			if(handle_ != INVALID_HANDLE_VALUE)CloseHandle(handle_);
			if(!temporary_.empty())DeleteFileW(temporary_.c_str());
		}

		DWORD Write(LPVOID data, DWORD size) override
		{
			DWORD written = 0;
			if(failed_ || handle_ == INVALID_HANDLE_VALUE)return 0;
			if(!WriteFile(handle_, data, size, &written, NULL))
			{
				failed_ = true;
				Fail(L"Write temporary save", GetLastError());
			}
			failed_ = written != size;
			return written;
		}

		// Archive writers revisit the table after writing the entry bodies.
		void Seek(int offset)
		{
			LARGE_INTEGER pos = {};
			pos.QuadPart = offset;
			if(!SetFilePointerEx(handle_, pos, NULL, FILE_BEGIN))Fail(L"Seek temporary save", GetLastError());
		}

		int Position() const
		{
			LARGE_INTEGER zero = {}, pos;
			if(!SetFilePointerEx(handle_, zero, &pos, FILE_CURRENT))Fail(L"Tell temporary save", GetLastError());
			if(pos.QuadPart < 0 || pos.QuadPart > INT_MAX)throw wexception(L"Invalid archive position");
			return static_cast<int>(pos.QuadPart);
		}

		void ReadExact(void* buffer, DWORD bytes)
		{
			DWORD read = 0;
			if(!ReadFile(handle_, buffer, bytes, &read, NULL))Fail(L"Read temporary save", GetLastError());
			if(read != bytes)throw wexception(L"Short archive table read");
		}

		void Commit()
		{
			if(failed_ || handle_ == INVALID_HANDLE_VALUE)throw wexception(L"Incomplete record write");
			if(!FlushFileBuffers(handle_))Fail(L"Flush temporary save", GetLastError());
			if(!CloseHandle(handle_))Fail(L"Close temporary save", GetLastError());
			handle_ = INVALID_HANDLE_VALUE;
			if(!MoveFileExW(temporary_.c_str(), destination_.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
				Fail(L"Replace save", GetLastError());
			temporary_.clear();
		}
	};
}
