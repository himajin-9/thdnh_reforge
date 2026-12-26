#pragma once

#include "File.hpp"

namespace archive_detail {
    bool InflateArchive(gstd::ByteBuffer& input, gstd::ByteBuffer& output, int limit);
}
