#pragma once

#include "../framework/EventTypes.hpp"

namespace autocore
{

class IEventBus
{
public:
    virtual ~IEventBus() = default;

    virtual void unsubscribe(SubscriptionId id) = 0;
};

} // namespace autocore