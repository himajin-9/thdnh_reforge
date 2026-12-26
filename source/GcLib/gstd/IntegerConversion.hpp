#pragma once
#include <climits>

namespace gstd {
	// The positive endpoint is exclusive: MSVC double rounds LLONG_MAX to 2^63.
	constexpr long double Int64Limit = 9223372036854775808.0L;

	inline bool FitsInt64(long double n)
	{
		return n >= -Int64Limit && n < Int64Limit;
	}

	inline long long ClampInt64(long double n)
	{
		if(FitsInt64(n))return static_cast<long long>(n);
		if(n >= Int64Limit)return LLONG_MAX;
		if(n < -Int64Limit)return LLONG_MIN;
		return 0; // NaN
	}

	inline long long AddClampedInt64(long long base, long long delta)
	{
		if(delta > 0 && base > LLONG_MAX - delta)return LLONG_MAX;
		if(delta < 0 && base < LLONG_MIN - delta)return LLONG_MIN;
		return base + delta;
	}

	// IDs and zero-based indices must never alias slot zero on invalid input.
	inline int ScriptIndex(long double n)
	{
		return n >= 0 && n <= INT_MAX ? static_cast<int>(n) : -1;
	}

	// Limit sparse allocation from a single argument or boss step number.
	inline bool CanGrowScriptList(int index)
	{
		return index >= 0 && index < 65536;
	}

	// Signed keys and stage labels may have valid negative values.
	inline bool TryInt32(long double n, int& result)
	{
		if(!(n >= INT_MIN && n <= INT_MAX))return false;
		result = static_cast<int>(n);
		return true;
	}

	// Normalized render priorities use nearest-slot rounding, unlike script indices.
	inline int RenderSlot(double priority, int count)
	{
		if(count <= 0)return -1;
		if(!(priority > 0))return 0;
		if(priority >= 1)return count - 1;
		return static_cast<int>(priority * (count - 1) + 0.5);
	}

	inline bool FitsIntDifference(int end, int start)
	{
		const long long delta = static_cast<long long>(end) - start;
		return delta >= INT_MIN && delta <= INT_MAX;
	}

	inline int ClampInt32(long double n)
	{
		if(n != n)return 0;
		if(n >= INT_MAX)return INT_MAX;
		if(n <= INT_MIN)return INT_MIN;
		return static_cast<int>(n);
	}
}
