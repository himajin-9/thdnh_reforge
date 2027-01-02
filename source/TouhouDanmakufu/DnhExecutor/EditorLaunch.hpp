#pragma once
#include <windows.h>
#include <shellapi.h>
#include <string>
#include <cwchar>

namespace EditorLaunch {
    enum Result { Normal = -1, Ready = 0, Stopped = 1, BadArguments = 2, IoError = 3 };

    struct Request {
        std::wstring script, player, workdir, config, log, stopEvent;
        bool check = false;
        bool diagnostics = false;
    };

    inline bool Absolute(const std::wstring& path) {
        if (path.size() < 3) return false;
        const wchar_t drive = path[0];
        return ((drive >= L'A' && drive <= L'Z') || (drive >= L'a' && drive <= L'z')) &&
               path[1] == L':' && path[2] == L'\\';
    }

    inline bool Resolve(std::wstring& path, const std::wstring& base) {
        for (auto& c : path) if (c == L'/') c = L'\\';
        if (path.empty() || path.find_first_of(L"\"<>|?*") != std::wstring::npos) return false;
        if (!Absolute(path)) {
            // Never inherit a per-drive current directory or an implicit drive.
            if (base.empty() || path.front() == L'\\' || path.find(L':') != std::wstring::npos) return false;
            path = base + L"\\" + path;
        }
        if (path.find(L':', 2) != std::wstring::npos) return false;
        wchar_t full[MAX_PATH];
        DWORD n = GetFullPathNameW(path.c_str(), MAX_PATH, full, nullptr);
        if (!n || n >= MAX_PATH) return false;
        path.assign(full, n);
        return true;
    }

    inline int Parse(int argc, wchar_t* const* argv, Request& result) {
        const wchar_t* names[] = {L"--script", L"--player", L"--workdir",
                                  L"--config", L"--log", L"--stop-event"};
        Request r;
        std::wstring* values[] = {&r.script, &r.player, &r.workdir, &r.config, &r.log, &r.stopEvent};
        bool known = false, invalid = false;
        for (int i = 1; i < argc; ++i) {
            if (!wcscmp(argv[i], L"--diagnostics") ||
                !wcsncmp(argv[i], L"--diagnostics=", wcslen(L"--diagnostics="))) {
#ifdef REFORGE_COMMIT
                if (i == 1 && !wcscmp(argv[i], L"--diagnostics=2")) {
                    known = r.diagnostics = true;
                    continue;
                }
#endif
                return BadArguments;
            }
            if (!wcscmp(argv[i], L"--check")) {
                if (r.check) return BadArguments;
                known = r.check = true;
                continue;
            }
            int k = 0;
            while (k < 6 && wcscmp(argv[i], names[k])) ++k;
            if (k == 6) { invalid = true; continue; }
            known = true;
            if (!values[k]->empty() || i + 1 >= argc || !argv[i+1][0] ||
                !wcsncmp(argv[i+1], L"--", 2)) return BadArguments;
            *values[k] = argv[++i];
        }
        if (!known) return Normal;
        if (invalid || argc != (r.check ? 8 : 13) + int(r.diagnostics) || !Resolve(r.workdir, L"")) return BadArguments;
        if (r.check && (!r.player.empty() || !r.config.empty() || !r.stopEvent.empty())) return BadArguments;
        if (!r.check && (!Resolve(r.player, r.workdir) || !Resolve(r.config, r.workdir))) return BadArguments;
        for (auto path : {&r.script, &r.log})
            if (!Resolve(*path, r.workdir)) return BadArguments;
        if (r.stopEvent.size() >= MAX_PATH) return BadArguments;
        result = r;
        return Ready;
    }

    inline int ReadCommandLine(Request& request) {
        int count = 0;
        auto args = CommandLineToArgvW(GetCommandLineW(), &count);
        if (!args) return BadArguments;
        int code = Parse(count, args, request);
        LocalFree(args);
        return code;
    }

    // One instance per run. The editor retains the original event handle.
    class Session {
        HANDLE stop_ = nullptr;
        HANDLE log_ = INVALID_HANDLE_VALUE;
        static bool Readable(const std::wstring& path) {
            HANDLE file = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ,
                                      nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
            if (file == INVALID_HANDLE_VALUE) return false;
            bool disk = GetFileType(file) == FILE_TYPE_DISK;
            CloseHandle(file);
            return disk;
        }
    public:
        Session() = default;
        Session(const Session&) = delete;
        Session& operator=(const Session&) = delete;
        ~Session() {
            if (stop_) CloseHandle(stop_);
            if (log_ != INVALID_HANDLE_VALUE) CloseHandle(log_);
        }
        HANDLE StopHandle() const { return stop_; }
        HANDLE LogHandle() const { return log_; }
        int Poll() const {
            if (!stop_) return Ready;
            DWORD status = WaitForSingleObject(stop_, 0);
            if (status == WAIT_TIMEOUT) return Ready;
            return status == WAIT_OBJECT_0 ? Stopped : IoError;
        }
        int Prepare(const Request& r) {
            if (stop_ || log_ != INVALID_HANDLE_VALUE) return IoError;
            if (!r.check) {
                stop_ = OpenEventW(SYNCHRONIZE, FALSE, r.stopEvent.c_str());
                if (!stop_) return IoError;
            }
            int state = Poll();
            if (state != Ready) return state;
            DWORD attr = GetFileAttributesW(r.workdir.c_str());
            if (attr == INVALID_FILE_ATTRIBUTES || !(attr & FILE_ATTRIBUTE_DIRECTORY)) return IoError;
            if (!Readable(r.script) || (!r.check && (!Readable(r.player) || !Readable(r.config)))) return IoError;
            state = Poll();
            if (state != Ready) return state;
            log_ = CreateFileW(r.log.c_str(), GENERIC_WRITE, FILE_SHARE_READ, nullptr,
                               CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
            return log_ == INVALID_HANDLE_VALUE ? IoError : Ready;
        }
    };
}
