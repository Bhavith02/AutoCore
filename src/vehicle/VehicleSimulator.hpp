#pragma once

#include "../common/Types.hpp"

#include <atomic>
#include <mutex>
#include <thread>

class VehicleSimulator
{
public:
    VehicleSimulator();
    ~VehicleSimulator();

    void start();
    void stop();

    VehicleData getCurrentData();

private:
    void simulationLoop();

private:
    std::thread m_thread;

    std::atomic<bool> m_running;

    std::mutex m_mutex;

    VehicleData m_currentData;
};