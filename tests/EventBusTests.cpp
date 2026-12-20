//a subscriber receives a published CrashEvent with the expected values.
#include <gtest/gtest.h>
#include <string>
#include <optional>
#include <functional>
#include <stdexcept>
#include <utility>
#include "autocore/framework/EventBus.hpp"
#include "autocore/events/CrashEvent.hpp"

TEST(EventBusTests, SubscriberReceivesPublishedCrashEvent) {
    autocore::EventBus eventBus;

    // Create a CrashEvent with expected values
    autocore::CrashEvent expectedEvent{1234567890, 9.81f};

    // Variable to hold the received event
    autocore::CrashEvent receivedEvent{0, 0.0f};

    // Subscribe to CrashEvent
    auto subscription = eventBus.subscribe<autocore::CrashEvent>([&receivedEvent](const autocore::CrashEvent& event) {
        receivedEvent = event;
    });

    // Publish the CrashEvent
    eventBus.publish(expectedEvent);

    // Verify that the received event matches the expected values
    EXPECT_EQ(receivedEvent.timestamp, expectedEvent.timestamp);
    EXPECT_FLOAT_EQ(receivedEvent.impact, expectedEvent.impact);
}

TEST(EventBusTests, MultipleSubscribersReceivePublishedCrashEvent){
    autocore::EventBus eventBus;

    // Create a CrashEvent with expected values
    autocore::CrashEvent expectedEvent{9876543210, 5.67f};

    // Variables to hold the received events for each subscriber
    autocore::CrashEvent receivedEvent1{0, 0.0f};
    autocore::CrashEvent receivedEvent2{0, 0.0f};

    // Subscribe two subscribers to CrashEvent
    auto subscription1 = eventBus.subscribe<autocore::CrashEvent>([&receivedEvent1](const autocore::CrashEvent& event) {
        receivedEvent1 = event;
    });

    auto subscription2 = eventBus.subscribe<autocore::CrashEvent>([&receivedEvent2](const autocore::CrashEvent& event) {
        receivedEvent2 = event;
    });

    // Publish the CrashEvent
    eventBus.publish(expectedEvent);

    // Verify that both subscribers received the expected values
    EXPECT_EQ(receivedEvent1.timestamp, expectedEvent.timestamp);
    EXPECT_FLOAT_EQ(receivedEvent1.impact, expectedEvent.impact);

    EXPECT_EQ(receivedEvent2.timestamp, expectedEvent.timestamp);
    EXPECT_FLOAT_EQ(receivedEvent2.impact, expectedEvent.impact);
}

TEST(EventBusTests, SubscriberDoesNotReceiveDifferentEventType) {
    autocore::EventBus eventBus;

    // Create a CrashEvent and another event type (e.g., std::string)
    autocore::CrashEvent crashEvent{2222222222, 7.89f};
    std::string stringEvent = "Another Test Event";

    // Variable to hold the received CrashEvent
    autocore::CrashEvent receivedCrashEvent{0, 0.0f};

    // Subscribe to CrashEvent
    auto crashSubscription = eventBus.subscribe<autocore::CrashEvent>([&receivedCrashEvent](const autocore::CrashEvent& event) {
        receivedCrashEvent = event;
    });

    // Publish a different event type (std::string)
    eventBus.publish(stringEvent);

    // Verify that the CrashEvent callback was not called (receivedCrashEvent should remain unchanged)
    EXPECT_EQ(receivedCrashEvent.timestamp, 0);
    EXPECT_FLOAT_EQ(receivedCrashEvent.impact, 0.0f);
}

TEST(EventBusTests, CallbackStopsReceivingEventsAfterSubscriptionDestroyed) {
    autocore::EventBus eventBus;

    // Create a CrashEvent
    autocore::CrashEvent crashEvent{3333333333, 1.23f};

    // Variable to hold the received CrashEvent
    autocore::CrashEvent receivedCrashEvent{0, 0.0f};

    {
        // Subscribe to CrashEvent
        auto crashSubscription = eventBus.subscribe<autocore::CrashEvent>([&receivedCrashEvent](const autocore::CrashEvent& event) {
            receivedCrashEvent = event;
        });

        // Publish the CrashEvent
        eventBus.publish(crashEvent);

        // Verify that the received event matches the expected values
        EXPECT_EQ(receivedCrashEvent.timestamp, crashEvent.timestamp);
        EXPECT_FLOAT_EQ(receivedCrashEvent.impact, crashEvent.impact);
    } // crashSubscription goes out of scope and is destroyed here

    // Reset the receivedCrashEvent to check if it changes after the second publish
    receivedCrashEvent = autocore::CrashEvent{0, 0.0f};

    // Publish the CrashEvent again
    eventBus.publish(crashEvent);

    // Verify that the receivedCrashEvent did not change after the subscription was destroyed
    EXPECT_EQ(receivedCrashEvent.timestamp, 0);
    EXPECT_FLOAT_EQ(receivedCrashEvent.impact, 0.0f);
}

//Test that moving transfers ownership: after moving a subscription, destroying the moved-from object must not unsubscribe the callback; the moved-to object should still keep it registered.
TEST(EventBusTests, MovingSubscriptionTransfersOwnership) {
    autocore::EventBus eventBus;

    // Create a CrashEvent
    autocore::CrashEvent crashEvent{4444444444, 3.21f};

    // Variable to hold the received CrashEvent
    autocore::CrashEvent receivedCrashEvent{0, 0.0f};

    //One way to keep the moved-to object alive outside the original’s scope is std::optional<autocore::Subscription>. It can start empty even though Subscription itself has no public default constructor.
    //Use std::move to transfer the subscription into it, let the original leave scope, then publish and check the callback still runs.
    std::optional<autocore::Subscription> movedSubscription;

    {
        // Subscribe to CrashEvent and move the subscription to another variable
        auto originalSubscription = eventBus.subscribe<autocore::CrashEvent>([&receivedCrashEvent](const autocore::CrashEvent& event) {
            receivedCrashEvent = event;
        });

        movedSubscription = std::move(originalSubscription);
    }

    // Publish the CrashEvent
    eventBus.publish(crashEvent);

    // Verify that the received event matches the expected values
    EXPECT_EQ(receivedCrashEvent.timestamp, crashEvent.timestamp);
    EXPECT_FLOAT_EQ(receivedCrashEvent.impact, crashEvent.impact);

    // Reset the receivedCrashEvent to check if it changes after the second publish
    receivedCrashEvent = autocore::CrashEvent{0, 0.0f};

    // Publish the CrashEvent again
    eventBus.publish(crashEvent);

    // Verify that the receivedCrashEvent still receives events after moving the subscription
    EXPECT_EQ(receivedCrashEvent.timestamp, crashEvent.timestamp);
    EXPECT_FLOAT_EQ(receivedCrashEvent.impact, crashEvent.impact);
}

TEST(EventBusTests, MovingSubscriptionDisablesOldCallback) {
    autocore::EventBus eventBus;

    // Create a CrashEvent
    autocore::CrashEvent crashEvent{5555555555, 4.56f};

    // Counters for the callbacks
    int callback1Count = 0;
    int callback2Count = 0;

    // Subscribe two callbacks to CrashEvent
    auto subscription1 = eventBus.subscribe<autocore::CrashEvent>([&callback1Count](const autocore::CrashEvent&) {
        ++callback1Count;
    });

    auto subscription2 = eventBus.subscribe<autocore::CrashEvent>([&callback2Count](const autocore::CrashEvent&) {
        ++callback2Count;
    });

    // Move-assign subscription1 into subscription2
    subscription2 = std::move(subscription1);

    // Publish the CrashEvent
    eventBus.publish(crashEvent);

    // Verify that only the moved-in callback (subscription2) runs
    EXPECT_EQ(callback1Count, 1); // Old callback now moved to subscription2, so it should run
    EXPECT_EQ(callback2Count, 0); // The original callback for subscription2 should not run anymore since it was replaced by subscription1's callback.
}

TEST(EventBusTests, SubscribingEmptyCallbackThrows) {
    autocore::EventBus eventBus;

    // Create an empty callback
    std::function<void(const autocore::CrashEvent&)> emptyCallback;

    // Verify that subscribing an empty callback throws std::invalid_argument
    EXPECT_THROW({
        eventBus.subscribe<autocore::CrashEvent>(emptyCallback);
    }, std::invalid_argument);
}

TEST(EventBusTests, PublishWithNoSubscribersDoesNotThrow) {
    autocore::EventBus eventBus;

    // Create a CrashEvent
    autocore::CrashEvent crashEvent{6666666666, 7.89f};

    // Verify that publishing with no subscribers does not throw any exceptions
    EXPECT_NO_THROW({
        eventBus.publish(crashEvent);
    });
}

TEST(EventBusTests, CallbackSubscribesAnotherCallbackDuringPublish) {
    autocore::EventBus eventBus;

    // Create a CrashEvent
    autocore::CrashEvent crashEvent{7777777777, 8.90f};

    // Variable to hold the received CrashEvent for the first callback
    autocore::CrashEvent receivedCrashEvent1{0, 0.0f};
    // Variable to hold the received CrashEvent for the second callback
    autocore::CrashEvent receivedCrashEvent2{0, 0.0f};

    // Keep the nested subscription alive and only create it once
    std::optional<autocore::Subscription> secondSubscription;
    bool secondSubscriptionCreated = false;

    // Subscribe the first callback to CrashEvent
    auto subscription1 = eventBus.subscribe<autocore::CrashEvent>([&](const autocore::CrashEvent& event) {
        receivedCrashEvent1 = event;

        // Subscribe the second callback during the first callback's execution
        if (!secondSubscriptionCreated) {
            secondSubscriptionCreated = true;
            secondSubscription.emplace(eventBus.subscribe<autocore::CrashEvent>([&](const autocore::CrashEvent& event) {
                receivedCrashEvent2 = event;
            }));
        }
    });

    // Publish the CrashEvent for the first time
    eventBus.publish(crashEvent);

    // Verify that only the first callback ran during the first publish
    EXPECT_EQ(receivedCrashEvent1.timestamp, crashEvent.timestamp);
    EXPECT_FLOAT_EQ(receivedCrashEvent1.impact, crashEvent.impact);
    EXPECT_EQ(receivedCrashEvent2.timestamp, 0); // Second callback should not have run yet
    EXPECT_FLOAT_EQ(receivedCrashEvent2.impact, 0.0f);

    // Reset the received events to check if they change after the second publish
    receivedCrashEvent1 = autocore::CrashEvent{0, 0.0f};
    receivedCrashEvent2 = autocore::CrashEvent{0, 0.0f};

    // Publish the CrashEvent for the second time
    eventBus.publish(crashEvent);

    // Verify that both callbacks ran during the second publish
    EXPECT_EQ(receivedCrashEvent1.timestamp, crashEvent.timestamp);
    EXPECT_FLOAT_EQ(receivedCrashEvent1.impact, crashEvent.impact);
    EXPECT_EQ(receivedCrashEvent2.timestamp, crashEvent.timestamp);
    EXPECT_FLOAT_EQ(receivedCrashEvent2.impact, crashEvent.impact);
}

TEST(EventBusTests, CallbackResetsOptionalSubscriptionDuringPublish) {
    autocore::EventBus eventBus;

    // Create a CrashEvent
    autocore::CrashEvent crashEvent{8888888888, 9.01f};

    // Variable to hold the received CrashEvent for the first callback
    autocore::CrashEvent receivedCrashEvent1{0, 0.0f};
    // Variable to hold the received CrashEvent for the second callback
    autocore::CrashEvent receivedCrashEvent2{0, 0.0f};

    // Keep the second subscription alive until the first callback resets it
    std::optional<autocore::Subscription> secondSubscription;

    // Subscribe the first callback to CrashEvent
    auto subscription1 = eventBus.subscribe<autocore::CrashEvent>([&](const autocore::CrashEvent& event) {
        receivedCrashEvent1 = event;

        // Reset the second subscription during the first publish
        secondSubscription.reset();
    });

    // Subscribe the second callback before publishing
    secondSubscription.emplace(eventBus.subscribe<autocore::CrashEvent>([&](const autocore::CrashEvent& event) {
        receivedCrashEvent2 = event;
    }));

    // Publish the CrashEvent for the first time
    eventBus.publish(crashEvent);

    // Verify that both callbacks ran during the first publish
    EXPECT_EQ(receivedCrashEvent1.timestamp, crashEvent.timestamp);
    EXPECT_FLOAT_EQ(receivedCrashEvent1.impact, crashEvent.impact);
    EXPECT_EQ(receivedCrashEvent2.timestamp, crashEvent.timestamp); // Second callback should have run once
    EXPECT_FLOAT_EQ(receivedCrashEvent2.impact, crashEvent.impact);

    // Reset the received events to check if they change after the second publish
    receivedCrashEvent1 = autocore::CrashEvent{0, 0.0f};
    receivedCrashEvent2 = autocore::CrashEvent{0, 0.0f};

    // Publish the CrashEvent for the second time
    eventBus.publish(crashEvent);

    // Verify that only the first callback ran during the second publish (second callback should not run)
    EXPECT_EQ(receivedCrashEvent1.timestamp, crashEvent.timestamp);
    EXPECT_FLOAT_EQ(receivedCrashEvent1.impact, crashEvent.impact);
    EXPECT_EQ(receivedCrashEvent2.timestamp, 0); // Second callback should not have run during the second publish
    EXPECT_FLOAT_EQ(receivedCrashEvent2.impact, 0.0f);
}

TEST(EventBusTests, SubscriberThrowsExceptionDuringPublish) {
    autocore::EventBus eventBus;

    // Create a CrashEvent
    autocore::CrashEvent crashEvent{9999999999, 2.34f};

    // Subscribe a callback that throws std::runtime_error
    auto subscription = eventBus.subscribe<autocore::CrashEvent>([](const autocore::CrashEvent&) {
        throw std::runtime_error("Callback exception");
    });

    // Verify that publishing the CrashEvent propagates the exception
    EXPECT_THROW({
        eventBus.publish(crashEvent);
    }, std::runtime_error);
}