#pragma once

#include <cstdint>

struct VehicleData
{
    double latitude;
    double longitude;

    double speedKmph;

    double heading;

    std::uint64_t timestamp;
};