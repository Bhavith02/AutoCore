#include "autocore/framework/Subscription.hpp"
#include "autocore/framework/IEventBus.hpp"

namespace autocore
{

Subscription::Subscription() : owner_(nullptr), id_(InvalidSubscription)
{
}

Subscription::Subscription(IEventBus* owner, SubscriptionId id) : owner_(owner), id_(id)
{
}

Subscription::~Subscription()
{
    if (owner_ != nullptr && id_ != InvalidSubscription)
    {
        owner_->unsubscribe(id_);
    }
}

Subscription::Subscription(Subscription&& other) noexcept
    : owner_(other.owner_), id_(other.id_)
{
    other.owner_ = nullptr;
    other.id_ = InvalidSubscription;
}

Subscription& Subscription::operator=(Subscription&& other) noexcept
{
    if (this != &other)
    {
        if (owner_ != nullptr && id_ != InvalidSubscription)
        {
            owner_->unsubscribe(id_);
        }

        owner_ = other.owner_;
        id_ = other.id_;

        other.owner_ = nullptr;
        other.id_ = InvalidSubscription;
    }
    return *this;
}

} // namespace autocore