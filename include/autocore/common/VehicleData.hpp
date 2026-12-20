#pragma once

#include <cstdint>

namespace autocore
{

struct VehicleData
{
    double latitude;
    double longitude;

    double speedKmph;

    double heading;

    double longitudinalAccelerationMps2;

    std::uint64_t timestamp;
};

} // namespace autocore