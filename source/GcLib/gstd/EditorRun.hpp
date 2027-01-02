#pragma once
#include <windows.h>
#include "EditorDiagnostic.hpp"
#include "ScriptVersion.hpp"
#include <string>
#include <mutex>

// One run per process. Attach before workers start and detach after they join.
// Handles are borrowed from the launch session for the duration of the run.
namespace EditorRun {
    inline std::string Quote(const std::wstring& text) {
        std::string bytes;
        if (!text.empty()) {
            int size = WideCharToMultiByte(CP_UTF8, 0, text.data(), (int)text.size(), nullptr, 0, nullptr, nullptr);
            bytes.resize(size);
            if (size) WideCharToMultiByte(CP_UTF8, 0, text.data(), (int)text.size(), &bytes[0], size, nullptr, nullptr);
        }
        const char hex[] = "0123456789abcdef";
        std::string out = "\"";
        for (unsigned char c : bytes) {
            if (c < 32) {
                out += "\\u00";
                out += hex[c >> 4];
                out += hex[c & 15];
            } else {
                if (c == '"' || c == '\\') out += '\\';
                out += (char)c;
            }
        }
        return out + '"';
    }

    class Run;
    inline Run*& Current() { static Run* run = nullptr; return run; }

    class Run {
        HANDLE log_, stop_;
        std::mutex lock_;
        int result_ = 0;
        bool finished_ = false;
        bool ready_ = false;
        const bool detailed_;
        void Write(std::string record) {
            record += '\n';
            DWORD written = 0;
            if ((!WriteFile(log_, record.data(), (DWORD)record.size(), &written, nullptr) ||
                 written != record.size() || !FlushFileBuffers(log_)) && !result_) result_ = 3;
        }
        static std::string Position(int n) { return n > 0 ? std::to_string(n) : "null"; }
    public:
        const std::wstring script, player, config;
        Run(HANDLE log, HANDLE stop, const std::wstring& main, const std::wstring& ship, const std::wstring& settings,
            bool detailed = false)
            : log_(log), stop_(stop), detailed_(detailed), script(main), player(ship), config(settings) {
            Write(detailed_ ? "{\"event\":\"start\",\"logVersion\":2,\"columnUnit\":\"unicodeScalar\",\"indexBase\":1}"
                            : "{\"event\":\"start\"}");
            Current() = this;
        }
        ~Run() { Current() = nullptr; }
        bool Detailed() const { return detailed_; }
        bool Poll() {
            std::lock_guard<std::mutex> guard(lock_);
            if (stop_ && !result_ && !finished_) {
                DWORD state = WaitForSingleObject(stop_, 0);
                if (state != WAIT_TIMEOUT) result_ = state == WAIT_OBJECT_0 ? 1 : 3;
            }
            return result_ != 0;
        }
        void Ready() {
            std::lock_guard<std::mutex> guard(lock_);
            if (finished_ || result_ || ready_) return;
            ready_ = true;
            Write("{\"event\":\"ready\"}");
        }
        void Log(const std::wstring& message) {
            std::lock_guard<std::mutex> guard(lock_);
            if (!detailed_ && !finished_ && !result_) Write("{\"event\":\"WriteLog\",\"message\":" + Quote(message) + "}");
        }
        void Warning(const std::wstring& message, const std::wstring& path, int line,
                     const char* id = nullptr) {
            std::lock_guard<std::mutex> guard(lock_);
            if (result_ || finished_) return;
            if (detailed_) {
                Diagnostic detail;
                detail.code = id;
                Write(detail.Record("warning", "script.warning", path, line));
                return;
            }
            Write(std::string("{\"event\":\"diagnostic\",\"severity\":\"warning\",\"code\":\"script.warning\"") +
                  ",\"message\":" + Quote(message) + ",\"path\":" + (path.empty() ? "null" : Quote(path)) +
                  ",\"line\":" + Position(line) + ",\"column\":null,\"vmLine\":null}");
        }
        void Fail(int code, const std::wstring& message, const std::wstring& path = L"", int line = -1, int vm = -1,
                  int column = -1, const Diagnostic* detail = nullptr) {
            std::lock_guard<std::mutex> guard(lock_);
            if (result_ || finished_) return;
            result_ = code;
            const char* kind = code == 3 ? "script.io" : code == 4 ? "script.compile" : "script.runtime";
            if (detailed_) {
                if (detail) Write(detail->Record("error", kind, path, line));
                else Write(Diagnostic().Record("error", kind, path, line));
                return;
            }
            Write(std::string("{\"event\":\"diagnostic\",\"severity\":\"error\",\"code\":\"") + kind +
                  "\",\"message\":" + Quote(message) + ",\"path\":" + (path.empty() ? "null" : Quote(path)) +
                  ",\"line\":" + Position(line) + ",\"column\":" + Position(column) + ",\"vmLine\":" + Position(vm) + "}");
        }
        void Reject(const std::wstring& path, const gstd::ScriptVersion::Diagnostic& error) {
            Diagnostic detail;
            detail.code = error.id;
            detail.scalar = error.scalar;
            detail.utf16 = error.column;
            Fail(4, error.message, path, error.line, -1, error.column, &detail);
        }
        int Finish() {
            std::lock_guard<std::mutex> guard(lock_);
            if (!finished_) {
                finished_ = true;
                Write("{\"event\":\"exit\",\"exitCode\":" + std::to_string(result_) + "}");
            }
            return result_;
        }
    };
    inline bool Done() { return Current() && Current()->Poll(); }
    inline void Failure(const std::wstring& message) {
        if (Current()) Current()->Fail(5, message);
    }
}
