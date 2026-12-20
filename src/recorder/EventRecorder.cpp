#include "autocore/recorder/EventRecorder.hpp"
#include "autocore/logger/Logger.hpp"

namespace autocore
{

EventRecorder::EventRecorder(std::size_t bufferSize)
    : m_bufferSize(bufferSize)
{
}

void EventRecorder::record(const VehicleData& data)
{
    std::lock_guard<std::mutex> lock(m_mutex);

    if (m_buffer.size() >= m_bufferSize)
    {
        m_buffer.pop_front();
    }

    m_buffer.push_back(data);
}

std::deque<VehicleData> EventRecorder::getRecordedData()
{
    std::lock_guard<std::mutex> lock(m_mutex);

    return m_buffer;
}

} // namespace autocore