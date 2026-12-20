#include "autocore/crash/CrashDetector.hpp"

#include <random>

namespace autocore
{

CrashDetector::CrashDetector()
    : m_crashThreshold(20.0)
{
}

CrashReport CrashDetector::simulateCrash(
    const VehicleData& vehicleData)
{
    static std::default_random_engine generator;

    std::uniform_real_distribution<double> distribution(
        10.0,
        50.0);

    const double impactForce = distribution(generator);

    CrashReport report{};

    report.timestamp = vehicleData.timestamp;
    report.impactForce = impactForce;
    report.severity = determineSeverity(impactForce);
    report.vehicleData = vehicleData;

    return report;
}

CrashSeverity CrashDetector::determineSeverity(
    double impactForce)
{
    CrashSeverity severity = CrashSeverity::LOW;
    if (impactForce < 20.0)
    {
        severity = CrashSeverity::LOW;
    }
    else if (impactForce < 35.0)
    {
        severity = CrashSeverity::MEDIUM;
    }
    else
    {
        severity = CrashSeverity::HIGH;
    }

    return severity;
}

} // namespace autocore