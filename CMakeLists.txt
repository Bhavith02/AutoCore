cmake_minimum_required(VERSION 3.16)

project(AutoCore)

set(CMAKE_CXX_STANDARD 20)

add_executable(
    autocore

    src/main.cpp

    src/common/Logger.cpp

    src/vehicle/VehicleSimulator.cpp

    src/recorder/EventRecorder.cpp

    src/crash/CrashDetector.cpp

    src/ecall/ECallManager.cpp

    src/framework/Subscription.cpp
)