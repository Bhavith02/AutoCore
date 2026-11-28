#include "crash/CrashDetector.hpp"
#include "recorder/EventRecorder.hpp"
#include "vehicle/VehicleSimulator.hpp"
#include "ecall/ECallManager.hpp"
#include "../include/framework/EventBus.hpp"
#include "../include/events/CrashEvent.hpp"

#include <chrono>
#include <iostream>
#include <thread>

int main()
{
    // VehicleSimulator vehicle;
    // EventRecorder recorder(30);
    // CrashDetector crashDetector;
    // ECallManager manager;

    // vehicle.start();

    // for (int i = 0; i < 10; ++i)
    // {
    //     std::this_thread::sleep_for(
    //         std::chrono::seconds(1));

    //     VehicleData data = vehicle.getCurrentData();

    //     recorder.record(data);
    // }

    // VehicleData crashData = vehicle.getCurrentData();

    // CrashEvent crash =
    //     crashDetector.simulateCrash(crashData);

    // std::cout
    //     << "\n========== CRASH DETECTED ==========\n"
    //     << "Impact Force: "
    //     << crash.impactForce
    //     << '\n';

    // manager.triggerECall(crash);

    // vehicle.stop();

    autocore::EventBus bus;

    {
        auto subscription = bus.subscribe<autocore::CrashEvent>(
            [](const autocore::CrashEvent& event)
            {
                std::cout << "Crash received! "
                          << "Impact: " << event.impact << '\n';
            });

        autocore::CrashEvent event{
            12345,
            8.5F
        };

        bus.publish(event);
    }

    std::cout << "Subscription destroyed\n";

    autocore::CrashEvent event{
        12346,
        9.0F
    };

    bus.publish(event);

    return 0;
}