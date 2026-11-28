#pragma once

#include <cstdint>

namespace autocore
{

struct CrashEvent
{
    std::uint64_t timestamp;
    float impact;
};

} // namespace autocore