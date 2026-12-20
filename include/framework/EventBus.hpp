#pragma once

#include <cstdint>
#include <memory>
#include <typeindex>
#include <unordered_map>
#include <utility>
#include <stdexcept>
#include "EventChannel.hpp"
#include "IEventBus.hpp"
#include "IEventChannel.hpp"
#include "Subscription.hpp"

namespace autocore
{

class EventBus : public IEventBus
{
public:
    EventBus() = default;
    ~EventBus() override = default;

    template <typename Event, typename Callback>
    Subscription subscribe(Callback&& callback);

    void unsubscribe(SubscriptionId id) override;

    template <typename Event>
    void publish(const Event& event);

private:
    std::unordered_map< std::type_index, std::unique_ptr<IEventChannel> > channels_;
    std::unordered_map< SubscriptionId, IEventChannel* > subscriptionIndex_;
    SubscriptionId nextSubscriptionId_{1};
};

template <typename Event, typename Callback>
Subscription EventBus::subscribe(Callback&& callback)
{
    //construct and check the callback wrapper before allocating an ID or creating a channel. Throw std::invalid_argument if it’s empty
    typename EventChannel<Event>::Callback cb{
        std::forward<Callback>(callback)
    };

    if (nullptr == cb)
    {
        throw std::invalid_argument("Callback function cannot be empty.");
    }

    SubscriptionId id = nextSubscriptionId_++;
    const std::type_index eventType = typeid(Event);

    auto it = channels_.find(eventType);
    if (it == channels_.end())
    {
        auto channel = std::make_unique<EventChannel<Event>>();
        channels_.emplace(eventType, std::move(channel));

        it = channels_.find(eventType);
    }

    auto* channel = dynamic_cast<EventChannel<Event>*>(it->second.get());

    if (channel == nullptr)
    {
        return Subscription{};
    }

    channel->subscribe(id, cb);

    subscriptionIndex_.emplace(id, channel);

    return Subscription{this, id};
}

void EventBus::unsubscribe(SubscriptionId id)
{
    if (id == InvalidSubscription)
    {
        return;
    }

    auto it = subscriptionIndex_.find(id);

    if (it == subscriptionIndex_.end())
    {
        return;
    }

    IEventChannel* channel = it->second;

    channel->unsubscribe(id);

    subscriptionIndex_.erase(it);
}

template <typename Event>
void EventBus::publish(const Event& event)
{
    const std::type_index eventType = typeid(Event);

    auto it = channels_.find(eventType);

    if (it == channels_.end())
    {
        return;
    }

    auto* channel = dynamic_cast<EventChannel<Event>*>(it->second.get());

    if (channel == nullptr)
    {
        return;
    }

    channel->publish(event);
}

} // namespace autocore