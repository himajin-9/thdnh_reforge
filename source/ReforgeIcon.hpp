#pragma once
#include <windows.h>
#include "Reforge.h"

// Set the two window icons independently of the shared dialog class.
inline void SetReforgeIcon(HWND window, HINSTANCE module = GetModuleHandleW(nullptr))
{
    for (int kind = ICON_BIG; kind >= ICON_SMALL; --kind) {
        const bool small = kind == ICON_SMALL;
        HANDLE icon = LoadImageW(module, MAKEINTRESOURCEW(IDI_REFORGE),
            IMAGE_ICON, GetSystemMetrics(small ? SM_CXSMICON : SM_CXICON),
            GetSystemMetrics(small ? SM_CYSMICON : SM_CYICON), LR_SHARED);
        if (icon) SendMessageW(window, WM_SETICON, kind, reinterpret_cast<LPARAM>(icon));
    }
}
