#pragma once

#include "../common/Types.hpp"

#include <cstddef>
#include <deque>
#include <mutex>

class EventRecorder
{
public:
    explicit EventRecorder(std::size_t bufferSize);

    void record(const VehicleData& data);

    std::deque<VehicleData> getRecordedData();

private:
    std::size_t m_bufferSize;

    std::deque<VehicleData> m_buffer;

    std::mutex m_mutex;
};