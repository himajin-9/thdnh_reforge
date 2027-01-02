#pragma once
#include "ScriptFailure.hpp"
#include "ScriptQualified.hpp"
#include <windows.h>
#include <wincrypt.h>
#include <algorithm>
#include <string>

namespace EditorRun {

static_assert(gstd::ScriptFailure::maxCallers == 8, "diagnostics 2 caller limit");

// Local association only. Do not emit paths or a reversible encoding of them.
inline std::string SourceId(std::wstring path) {
    std::replace(path.begin(), path.end(), L'\\', L'/');
    if (path.size() < 3 || path.size() >= MAX_PATH || path[1] != L':' || path[2] != L'/' ||
        !((path[0] >= L'A' && path[0] <= L'Z') || (path[0] >= L'a' && path[0] <= L'z'))) return "null";
    HCRYPTPROV provider = 0;
    HCRYPTHASH hash = 0;
    BYTE bytes[32];
    DWORD size = sizeof bytes;
    if (!CryptAcquireContextW(&provider, nullptr, nullptr, PROV_RSA_AES, CRYPT_VERIFYCONTEXT | CRYPT_SILENT))
        return "null";
    const bool ok = CryptCreateHash(provider, CALG_SHA_256, 0, 0, &hash) &&
        CryptHashData(hash, reinterpret_cast<const BYTE*>(path.data()), DWORD(path.size() * sizeof(wchar_t)), 0) &&
        CryptGetHashParam(hash, HP_HASHVAL, bytes, &size, 0) && size == sizeof bytes;
    if (hash) CryptDestroyHash(hash);
    CryptReleaseContext(provider, 0);
    if (!ok) return "null";
    const char* digits = "0123456789abcdef";
    std::string result = "\"";
    for (BYTE b : bytes) {
        result += digits[b >> 4];
        result += digits[b & 15];
    }
    return result + '"';
}

struct Diagnostic {
    int scalar = 0, utf16 = 0, endScalar = 0, endUtf16 = 0;
    const char* code = nullptr;
    const gstd::ScriptFailure* failure = nullptr;
    struct Frame { std::wstring path; int line; };
    std::vector<Frame> callers;

    static std::string Position(int n) { return n > 0 ? std::to_string(n) : "null"; }
    static std::string Name(const std::string& name) {
        if (name.empty() || name.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_[]")
            != std::string::npos || name.compare(0, 7, "unknown") == 0) return "null";
        return "\"" + name + "\"";
    }

    // Only these registered names have no unqualified spelling. Never
    // accept arbitrary qualified text from a script or a host as an API.
    static std::string Api(const std::string& name) {
        if (script_detail::is_qualified_api(name)) return "\"" + name + "\"";
        return Name(name);
    }

    // Only fields from typed metadata are admitted. The legacy message, values
    // and user identifiers are deliberately absent from this interface.
    std::string Record(const char* severity, const char* fallback, const std::wstring& path, int line) const {
        const auto* f = failure;
        const char* id = f && f->code ? f->code : code ? code : fallback;
        std::string record = std::string("{\"event\":\"diagnostic\",\"severity\":\"") + severity +
            "\",\"code\":\"" + id + "\",\"sourceId\":" + SourceId(path) + ",\"line\":" + Position(line) +
            ",\"column\":" + Position(scalar) + ",\"utf16Column\":" + Position(utf16) +
            ",\"endColumn\":" + Position(endScalar) + ",\"endUtf16Column\":" + Position(endUtf16) +
            ",\"api\":" + (f ? Api(f->api) : "null");
        if (f && f->expectedCount >= 0 && f->actualCount >= 0) {
            record += ",\"argument\":" + std::to_string(1 + (std::min)(f->expectedCount, f->actualCount)) +
                ",\"expected\":" + std::to_string(f->expectedCount) + ",\"actual\":" + std::to_string(f->actualCount);
        } else {
            record += std::string(",\"argument\":") + Position(f ? f->argument : 0) +
                ",\"expected\":" + (f ? Name(f->expectedType) : "null") +
                ",\"actual\":" + (f ? Name(f->actualType) : "null");
        }
        if (f && f->length >= 0)
            record += ",\"index\":" + std::to_string(f->index) + ",\"length\":" + std::to_string(f->length);
        else record += ",\"index\":null,\"length\":null";
        if (!f || !f->hasStack) return record + ",\"callers\":null,\"truncated\":null}";
        record += ",\"callers\":[";
        for (const auto& frame : callers) {
            if (record.back() != '[') record += ',';
            record += "{\"sourceId\":" + SourceId(frame.path) + ",\"line\":" + Position(frame.line) + "}";
        }
        return record + "],\"truncated\":" + (f->truncated ? "true}" : "false}");
    }
};

}
