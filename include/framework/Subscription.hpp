#include <cstdint>
#include "../framework/EventTypes.hpp"

namespace autocore
{
    class IEventBus;
    class EventBus;

    class Subscription
    {
    public:
        ~Subscription();
        Subscription(const Subscription &) = delete;
        Subscription &operator=(const Subscription &) = delete;
        Subscription(Subscription &&other) noexcept;
        Subscription &operator=(Subscription &&other) noexcept;

    private:
        friend class EventBus;
        Subscription();
        Subscription(IEventBus* owner, SubscriptionId id);

        IEventBus *owner_;
        SubscriptionId id_;
    };
}