# DDR-001: Module Communication (Draft)

## **Problem**

Vehicle data is generated periodically and must be consumed by multiple independent modules (Recorder, CrashDetector, Logger, Analytics, etc.).

## **Options Considered**

### **Option 1: Direct function calls**

Vehicle calls every consumer directly.

**Pros**
- Simple.
- Easy to understand.

**Cons**
- Tight coupling.
- Every new module requires changes to Vehicle.
- Difficult to maintain as the system grows.

---

### **Option 2: Shared state with polling**

Vehicle updates shared data. Consumers periodically query it.

**Pros**
- Vehicle is unaware of consumers.
- Simple implementation.

**Cons**
- Wasted CPU cycles due to polling.
- Transient events can be missed.
- Consumers choose their own polling frequency, leading to inconsistent behavior.

---

### **Option 3: Publish–Subscribe (Selected)**

Vehicle publishes events to a communication layer. Interested modules subscribe and receive notifications.

**Pros**
- Loose coupling.
- No unnecessary polling.
- Easy to add or remove consumers.
- Scales well with additional modules.

**Cons**
- More complex implementation.
- Requires a communication framework (Event Bus).
- Debugging event flow can be harder than direct calls.

---

## **Decision**

We will implement a Publish–Subscribe architecture using an Event Bus.

## **Consequences**

- Vehicle only produces data.
- Consumers are independent.
- New modules can be added without modifying Vehicle.
- Communication logic is centralized in one framework component.