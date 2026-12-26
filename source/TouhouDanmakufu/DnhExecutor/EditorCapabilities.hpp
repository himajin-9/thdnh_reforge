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

    inline int Dispatch(const wchar_t* args) {
        if (!args || !wcsstr(args, L"--editor-capabilities")) return -1;
        int count = 0;
        LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &count);
        if (!argv) return 2;
        bool query = false;
        for (int i = 1; i < count; ++i)
            if (!wcscmp(argv[i], L"--editor-capabilities")) query = true;
        LocalFree(argv);
        if (!query) return -1;
        if (count != 2) return 2;

        const HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
        const DWORD size = sizeof(response) - 1;
        DWORD written = 0;
        if (!output || output == INVALID_HANDLE_VALUE ||
            !WriteFile(output, response, size, &written, nullptr) || written != size)
            return 3;
        return 0;
    }
}
