#pragma once

#include "Types.hpp"

#include <cstdint>

enum class CrashSeverity
{
    LOW,
    MEDIUM,
    HIGH
};

struct CrashEvent
{
    std::uint64_t timestamp;

    double impactForce;

    CrashSeverity severity;

    VehicleData vehicleData;
};