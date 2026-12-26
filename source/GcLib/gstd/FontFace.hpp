#pragma once

#include <windows.h>

namespace gstd
{
	// DxCharCacheKey compares the complete LOGFONT, including bytes after NUL.
	inline void SetFontFace(LOGFONTW& info, const wchar_t* face, BYTE defaultCharset)
	{
		ZeroMemory(info.lfFaceName, sizeof(info.lfFaceName));
		if(!face)face = L"";
		lstrcpynW(info.lfFaceName, face, LF_FACESIZE);
		info.lfCharSet = defaultCharset;
		for(; *face; ++face)
		{
			if(!IsCharAlphaNumericW(*face) && *face != L' ' && *face != L'-')
			{
				info.lfCharSet = SHIFTJIS_CHARSET;
				break;
			}
		}
	}
}
