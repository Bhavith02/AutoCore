#include "autocore/crash/CrashDetector.hpp"
#include "autocore/recorder/EventRecorder.hpp"
#include "autocore/vehicle/VehicleSimulator.hpp"
#include "autocore/ecall/ECallManager.hpp"
#include "autocore/framework/EventBus.hpp"
#include "autocore/events/CrashEvent.hpp"

#include <chrono>
#include <iostream>
#include <thread>

int main()
{
    // autocore::VehicleSimulator vehicle;
    // autocore::EventRecorder recorder(30);
    // autocore::CrashDetector crashDetector;
    // autocore::ECallManager manager;

    // vehicle.start();

    // for (int i = 0; i < 10; ++i)
    // {
    //     std::this_thread::sleep_for(
    //         std::chrono::seconds(1));

    //     autocore::VehicleData data = vehicle.getCurrentData();

    //     recorder.record(data);
    // }

    // autocore::VehicleData crashData = vehicle.getCurrentData();

    // autocore::CrashReport crash =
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