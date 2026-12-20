#include "autocore/vehicle/VehicleSimulator.hpp"

#include "autocore/logger/Logger.hpp"

#include <chrono>
#include <iomanip>
#include <random>
#include <sstream>

namespace autocore
{

VehicleSimulator::VehicleSimulator()
    : m_running(false)
{
    m_currentData.latitude = 12.9716;
    m_currentData.longitude = 77.5946;

    m_currentData.speedKmph = 60.0;
    m_currentData.heading = 0.0;
    m_currentData.timestamp = 0;

    m_currentData.longitudinalAccelerationMps2 = 0.0;
}

VehicleSimulator::~VehicleSimulator()
{
    stop();
}

void VehicleSimulator::start()
{
    if (m_running)
    {
        return;
    }

    m_running = true;

    m_thread = std::thread(
        &VehicleSimulator::simulationLoop,
        this);
}

void VehicleSimulator::stop()
{
    m_running = false;

    if (m_thread.joinable())
    {
        m_thread.join();
    }
}

VehicleData VehicleSimulator::getCurrentData()
{
    std::lock_guard<std::mutex> lock(m_mutex);

    return m_currentData;
}

void VehicleSimulator::simulationLoop()
{
    std::default_random_engine generator;

    std::uniform_real_distribution<double> speedChange(-3.0, 3.0);
    std::uniform_real_distribution<double> headingChange(-5.0, 5.0);

    while (m_running)
    {
        {
            std::lock_guard<std::mutex> lock(m_mutex);

            m_currentData.speedKmph += speedChange(generator);

            if (m_currentData.speedKmph < 0)
            {
                m_currentData.speedKmph = 0;
            }

            m_currentData.heading += headingChange(generator);

            m_currentData.latitude += 0.0001;
            m_currentData.longitude += 0.0001;

            m_currentData.timestamp = static_cast<std::uint64_t>(
                std::chrono::duration_cast<std::chrono::milliseconds>(
                    std::chrono::system_clock::now().time_since_epoch())
                    .count());
        }

        VehicleData copy = getCurrentData();

        std::ostringstream stream;

        stream << std::fixed << std::setprecision(4);

        stream
            << "[Vehicle] "
            << "Speed=" << copy.speedKmph
            << " km/h "
            << "Heading=" << copy.heading
            << " Lat=" << copy.latitude
            << " Lon=" << copy.longitude
            << " Timestamp=" << copy.timestamp;

        Logger::log(stream.str());

        std::this_thread::sleep_for(
            std::chrono::seconds(1));
    }
}

} // namespace autocore