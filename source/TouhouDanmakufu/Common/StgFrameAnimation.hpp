#pragma once

#include <cstdint>
#include <vector>
#include <windows.h>

// Shot and item definitions use inclusive end frames, including frame zero.
class StgFrameAnimation {
    struct Entry {
        RECT rect;
        std::int64_t end;
    };
    std::vector<Entry> entries_;
public:
    void Add(int duration, const RECT& rect) {
        const std::int64_t previous = entries_.empty() ? 0 : entries_.back().end;
        entries_.push_back({rect, previous + duration});
    }

    RECT GetRect(int frame, const RECT& fallback) const {
        if(entries_.empty() || entries_.back().end == 0)return fallback;
        const auto position = frame % entries_.back().end;
        for(const auto& entry : entries_)
            if(entry.end >= position)return entry.rect;
        return fallback;
    }
};
