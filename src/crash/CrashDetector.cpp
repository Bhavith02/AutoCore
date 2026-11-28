#include "CrashDetector.hpp"

#include <random>

CrashDetector::CrashDetector()
    : m_crashThreshold(20.0)
{
}

CrashEvent CrashDetector::simulateCrash(
    const VehicleData& vehicleData)
{
    static std::default_random_engine generator;

    std::uniform_real_distribution<double> distribution(
        10.0,
        50.0);

    const double impactForce = distribution(generator);

    CrashEvent event{};

    event.timestamp = vehicleData.timestamp;
    event.impactForce = impactForce;
    event.severity = determineSeverity(impactForce);
    event.vehicleData = vehicleData;

    return event;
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