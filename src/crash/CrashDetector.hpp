#pragma once

#include "../common/Events.hpp"

class CrashDetector
{
public:
    CrashDetector();

    CrashEvent simulateCrash(const VehicleData& vehicleData);

private:
    CrashSeverity determineSeverity(double impactForce);

private:
    double m_crashThreshold;
};