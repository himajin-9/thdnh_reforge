#pragma once
#include "../../Reforge.h"
#include <windows.h>
#include <shellapi.h>
#include <cwchar>

namespace EditorCapabilities {
    // The manifest generator reads this same record from the linked executable.
    // The whole-file digest in the manifest distinguishes builds with equal timestamps.
    static const char response[] =
        "{\"protocol\":1,\"product\":\"th_dnh\",\"version\":\"" REFORGE_VERSION "\",\"commit\":" REFORGE_COMMIT_JSON ","
        "\"buildId\":\"win11-x64-" __DATE__ "-" __TIME__ "\","
        "\"options\":[\"--script\",\"--player\",\"--workdir\",\"--config\",\"--log\",\"--stop-event\"],\"logVersion\":1,\"dictionaryVersion\":null,\"checkVersion\":1}\n";

#ifdef REFORGE_COMMIT
    // Separate marker for the offline exporter. Unversioned builds cannot
    // identify a matching dictionary and must not advertise this extension.
    static const char generations[] =
        "{\"generationQueryVersion\":1,\"protocol\":1,\"product\":\"th_dnh\","
        "\"version\":\"" REFORGE_VERSION "\",\"commit\":" REFORGE_COMMIT_JSON ","
        "\"buildId\":\"win11-x64-" __DATE__ "-" __TIME__ "\","
        "\"defaultGeneration\":3,\"generations\":[3,4],\"dictionaryVersion\":2,"
        "\"dictionaries\":{\"3\":\"th_dnh.g3.v2.json\",\"4\":\"th_dnh.g4.v2.json\"}}\n";

    static const char diagnostics[] =
        "{\"diagnosticVersion\":2,\"protocol\":1,\"product\":\"th_dnh\","
        "\"version\":\"" REFORGE_VERSION "\",\"commit\":" REFORGE_COMMIT_JSON ","
        "\"buildId\":\"win11-x64-" __DATE__ "-" __TIME__ "\","
        "\"logVersion\":2,\"columnUnit\":\"unicodeScalar\",\"indexBase\":1,\"maxCallers\":8}\n";
#endif

    template <size_t N>
    inline int Write(const char (&record)[N]) {
        const HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
        const DWORD size = N - 1;
        DWORD written = 0;
        if (!output || output == INVALID_HANDLE_VALUE ||
            !WriteFile(output, record, size, &written, nullptr) || written != size)
            return 3;
        return 0;
    }

    inline int Dispatch(const wchar_t* args) {
        if (!args || (!wcsstr(args, L"--editor-capabilities") && !wcsstr(args, L"--generations")))
            return -1;
        int count = 0;
        LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &count);
        if (!argv) return 2;
        int result = -1;
        // Never fall through to the normal menu for a malformed request.
        for (int i = 1; i < count; ++i)
            if (!wcscmp(argv[i], L"--editor-capabilities") || !wcscmp(argv[i], L"--generations") ||
                !wcsncmp(argv[i], L"--editor-capabilities=", wcslen(L"--editor-capabilities=")) ||
                !wcsncmp(argv[i], L"--generations=", wcslen(L"--generations=")))
                result = 2;
        if (count >= 2 && !wcscmp(argv[1], L"--editor-capabilities")) {
            if (count == 2) result = Write(response);
#ifdef REFORGE_COMMIT
            if (count == 3 && !wcscmp(argv[2], L"--generations=1")) result = Write(generations);
            if (count == 3 && !wcscmp(argv[2], L"--diagnostics=2")) result = Write(diagnostics);
#endif
        }
        LocalFree(argv);
        return result;
    }
}
