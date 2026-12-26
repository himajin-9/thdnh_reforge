#pragma once
#include <windows.h>

// timeGetTime counts milliseconds modulo 2^32. Zero is a valid start tick.
class StgElapsedTimer {
    DWORD start_ = 0;
    bool started_ = false;
public:
    void Start(DWORD tick) { start_ = tick; started_ = true; }
    DWORD StartTime() const { return start_; }
    DWORD Elapsed(DWORD now) const { return started_ ? now - start_ : 0; }
};
