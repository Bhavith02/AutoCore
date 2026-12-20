#pragma once

#include "autocore/common/CrashReport.hpp"

namespace autocore
{

class CrashDetector
{
public:
    CrashDetector();

    CrashReport simulateCrash(const VehicleData& vehicleData);

private:
    CrashSeverity determineSeverity(double impactForce);

private:
    double m_crashThreshold;
};

} // namespace autocore