#pragma once

#include <functional>
#include <unordered_map>
#include <utility>

#include "EventTypes.hpp"
#include "IEventChannel.hpp"

namespace autocore
{

template <typename Event>
class EventChannel : public IEventChannel
{
public:
    using Callback = std::function<void(const Event&)>;

    void subscribe(SubscriptionId id, Callback callback);
    void unsubscribe(SubscriptionId id) override;
    void publish(const Event& event);

private:
    std::unordered_map<SubscriptionId, Callback> subscribers_;
};

template <typename Event>
void EventChannel<Event>::subscribe(
    SubscriptionId id,
    Callback callback)
{
    subscribers_.emplace(id, std::move(callback));
}

template <typename Event>
void EventChannel<Event>::unsubscribe(SubscriptionId id)
{
    subscribers_.erase(id);
}

template <typename Event>
void EventChannel<Event>::publish(const Event& event)
{
    for (const auto& [id, callback] : subscribers_)
    {
        (void)id;
        callback(event);
    }
}

} // namespace autocore