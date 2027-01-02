#pragma once
#include <string>
#include <vector>

namespace gstd {

// Byte offsets belong to the expanded input and never cross the editor boundary.
// Keep the original VM line for v1. An identifier may precede it by several lines.
struct ScriptSite {
    int line = 0;
    int offset = -1;
    int width = 0;
    bool native = false;
};

struct ScriptFailure {
    static constexpr unsigned maxCallers = 8;
    ScriptSite site;
    const char* code = nullptr;
    std::string api, expectedType, actualType;
    int argument = 0;
    int expectedCount = -1, actualCount = -1;
    int index = 0, length = -1;
    bool hasStack = false, truncated = false;
    std::vector<int> callers;
};

}
