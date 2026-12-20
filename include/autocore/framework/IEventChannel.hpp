#pragma once
#include "EventTypes.hpp"

namespace autocore
{

class IEventChannel
{
public:
    virtual ~IEventChannel() = default;
    virtual void unsubscribe(SubscriptionId id) = 0;
};

} // namespace autocore