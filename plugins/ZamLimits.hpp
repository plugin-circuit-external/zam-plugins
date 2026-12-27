// What goes into and comes out of the plugins: a sample that is no finite number counts as 0, and none is louder than 40 dBFS.
// One bad sample would otherwise stay in the filters and delay lines, or come out as a burst.

#ifndef ZAM_LIMITS_HPP_INCLUDED
#define ZAM_LIMITS_HPP_INCLUDED

#include <algorithm>
#include <cmath>

static inline float zam_input(float v)
{
	return std::isfinite(v) ? std::max(-100.f, std::min(100.f, v)) : 0.f;
}

// Just below 100: some hosts take a sample of 100 or more for a fault and silence it
static inline float zam_output(float v)
{
	const float highest = std::nextafter(100.f, 0.f);
	return std::isfinite(v) ? std::max(-highest, std::min(highest, v)) : 0.f;
}

#endif
