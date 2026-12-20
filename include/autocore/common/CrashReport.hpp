#pragma once

#include "VehicleData.hpp"

#include <cstdint>

namespace autocore
{

enum class CrashSeverity
{
    LOW,
    MEDIUM,
    HIGH
};

struct CrashReport
{
    std::uint64_t timestamp;

    double impactForce;

    CrashSeverity severity;

    VehicleData vehicleData;
};

} // namespace autocore