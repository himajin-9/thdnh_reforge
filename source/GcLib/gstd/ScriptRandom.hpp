#pragma once

#include <cfloat>
#include <cmath>
#include <cstdint>

namespace script_detail {
namespace random_range {

// Validate before asking the stage's generator for a word. The script real
// type can be wider than binary64 on cross builds.
template<class Next>
bool real(long double lower, long double upper, Next next, long double& result)
{
	if(!(lower >= -DBL_MAX && lower < upper && upper <= DBL_MAX)) return false;
	const double lo = static_cast<double>(lower);
	const double hi = static_cast<double>(upper);
	if(!(lo < hi)) return false;

	const std::uint32_t word = next();
	if(word == 0)
	{
		result = lo;
		return true;
	}

	const double t = static_cast<double>(word) / 4294967296.0;
	double sample;
	// Round the products before addition, even when FP contraction is enabled.
	// Splitting opposite signs also avoids overflow of hi - lo.
	if(std::signbit(lo) == std::signbit(hi))
	{
		const volatile double offset = (hi - lo) * t;
		sample = lo + offset;
	}
	else
	{
		const volatile double left = lo * (1.0 - t);
		const volatile double right = hi * t;
		sample = left + right;
	}
	if(sample < lo) sample = lo;
	if(sample >= hi) sample = std::nextafter(hi, lo);
	result = sample;
	return true;
}

template<class Next>
bool integer(long double lower, long double upper, Next next, long double& result)
{
	if(!(lower >= -2147483648.0L && lower < upper && upper <= 2147483648.0L)) return false;
	const auto lo = static_cast<std::int64_t>(lower);
	const auto hi = static_cast<std::int64_t>(upper);
	if(lo != lower || hi != upper) return false;

	// Both the width and the exclusive limit can equal 2^32.
	constexpr std::uint64_t count = std::uint64_t{1} << 32;
	const std::uint64_t width = static_cast<std::uint64_t>(hi - lo);
	const std::uint64_t limit = count / width * width;
	std::uint32_t word;
	do {
		word = next();
	} while(word >= limit);
	result = static_cast<long double>(lo + static_cast<std::int64_t>(word % width));
	return true;
}

} // namespace random_range
} // namespace script_detail
