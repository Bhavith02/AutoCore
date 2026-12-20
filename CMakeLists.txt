cmake_minimum_required(VERSION 3.16)

project(AutoCore)

set(CMAKE_CXX_STANDARD 20)

enable_testing()

add_test(NAME autocore_test COMMAND autocore_test)

include(FetchContent)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG release-1.11.0
)

FetchContent_MakeAvailable(googletest)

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

target_include_directories(autocore
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_executable(
    autocore_test

    tests/EventBusTests.cpp
    src/framework/Subscription.cpp
)

target_link_libraries(autocore_test
    PRIVATE
        GTest::gtest_main
)

target_include_directories(autocore_test
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)