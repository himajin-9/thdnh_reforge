#pragma once
#include <windows.h>
#include <algorithm>
#include "../gstd/IntegerConversion.hpp"

namespace PixelWindow {
	// Keep the legacy division order and truncate toward zero, even outside the window.
	inline LONG MouseCoordinate(LONG position, LONG clientSize, int screenSize)
	{
		if(clientSize == 0)return position;
		if(screenSize == 0)return 0;
		const double ratio = static_cast<double>(clientSize) / screenSize;
		return gstd::ClampInt32(position / ratio);
	}

	// Game dimensions are physical pixels. Keep the viewer's dialog controls
	// system-DPI aware, and use per-monitor awareness for the game window.
	inline void EnableDpiAwareness(bool perMonitor)
	{
		if(perMonitor) {
			typedef BOOL (WINAPI *SetContext)(HANDLE);
			auto setContext = reinterpret_cast<SetContext>(
				GetProcAddress(GetModuleHandleW(L"user32.dll"), "SetProcessDpiAwarenessContext"));
			if(setContext && setContext(reinterpret_cast<HANDLE>(-4)))return; // PER_MONITOR_AWARE_V2
		}
		SetProcessDPIAware();
	}

	inline SIZE Frame(HWND window, UINT dpi = 0)
	{
		DWORD style = WS_OVERLAPPEDWINDOW & ~WS_SIZEBOX;
		RECT rect = {};
		HMODULE user = GetModuleHandleW(L"user32.dll");
		typedef UINT (WINAPI *GetDpi)(HWND);
		typedef BOOL (WINAPI *Adjust)(LPRECT, DWORD, BOOL, DWORD, UINT);
		auto getDpi = reinterpret_cast<GetDpi>(GetProcAddress(user, "GetDpiForWindow"));
		auto adjust = reinterpret_cast<Adjust>(GetProcAddress(user, "AdjustWindowRectExForDpi"));
		if(!dpi && window && getDpi)dpi = getDpi(window);
		if(!dpi || !adjust || !adjust(&rect, style, FALSE, 0, dpi))
			AdjustWindowRectEx(&rect, style, FALSE, 0);
		return {rect.right - rect.left, rect.bottom - rect.top};
	}

	// The viewer truncates each intermediate result to a physical pixel.
	inline SIZE FitViewer(int width, int height, int sourceWidth, int sourceHeight)
	{
		if(width <= 0 || height <= 0 || sourceWidth <= 0 || sourceHeight <= 0)return {0, 0};
		const double wh = static_cast<double>(sourceWidth) / sourceHeight;
		const double hw = static_cast<double>(sourceHeight) / sourceWidth;
		const double desiredWidth = height / hw;
		if(desiredWidth < width)width = static_cast<int>(desiredWidth);
		const double desiredHeight = width / wh;
		if(desiredHeight < height)height = static_cast<int>(desiredHeight);
		return {static_cast<LONG>((std::min)(height / hw, static_cast<double>(width))), height};
	}

	inline SIZE Fit(int width, int height, int sourceWidth, int sourceHeight)
	{
		if(width <= 0 || height <= 0 || sourceWidth <= 0 || sourceHeight <= 0)return {0, 0};
		if((long long)width * sourceHeight <= (long long)height * sourceWidth)
			return {width, MulDiv(width, sourceHeight, sourceWidth)};
		return {MulDiv(height, sourceWidth, sourceHeight), height};
	}
}
