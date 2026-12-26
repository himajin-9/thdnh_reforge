#pragma once
#include "../../GcLib/gstd/IntegerConversion.hpp"
#include <windows.h>

namespace StgRenderMath {
	inline int Span(LONG first, LONG last)
	{
		return gstd::ClampInt32(static_cast<long long>(last) - first);
	}

	inline RECT Centered(const RECT& source)
	{
		const int w = Span(source.left, source.right);
		const int h = Span(source.top, source.bottom);
		// Preserve the extra pixel on the positive side for odd sprite sizes.
		return RECT{-(w / 2), -(h / 2), w / 2 + (w % 2 == 1), h / 2 + (h % 2 == 1)};
	}

	inline int LaserSourceWidth(int width)
	{
		return static_cast<int>(static_cast<long long>(width) * 2 / 3);
	}
}
