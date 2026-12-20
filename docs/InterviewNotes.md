# AutoCore — Interview Notes

Notes for talking about AutoCore in interviews. Structured around the four design questions and the core OOP/SOLID concepts the project demonstrates.

---

## How to Answer the Four Design Questions

Whenever a design is discussed, answer:

1. **What problem are we trying to solve?**
2. **What solutions can we think of?**
3. **What are the trade-offs of each?**
4. **Why did we choose this one?**

### Example — Module Communication

Most candidates answer:
> "We used the Observer Pattern."

You answer:
> "Initially we evaluated direct calls and polling. Direct calls created tight coupling, while polling caused unnecessary CPU usage and risked missing transient events. Since we needed one producer and multiple independent consumers, we chose a publish–subscribe model with an Event Bus."

---

## Key Concepts & Definitions

### Coupling
Coupling is the degree to which one module must know about another module in order to do its own job.

### Direct Function Calls
Direct function calls are actually the fastest way to communicate in C++. The problem is not efficiency — it is maintainability and scalability. Direct calls create tight coupling and reduce extensibility.

### Interfaces
Interfaces don't hide implementation for the sake of hiding it. They define a stable contract while allowing implementations to change independently.

### Dependency Inversion Principle (DIP)
The "D" in SOLID. In simplified terms:
> High-level modules should not depend on low-level modules. Both should depend on abstractions.

---

## Talking Points for AutoCore

### Overall System
- AutoCore is a C++20 simulator for a **crash recorder + eCall** system.
- Modules: `VehicleSimulator`, `EventRecorder`, `CrashDetector`, `ECallManager`, shared `Logger`.

### Vehicle Telemetry
- Background thread produces telemetry every second.
- `std::atomic<bool>` controls shutdown; `std::mutex` protects the snapshot.
- **Interview angle:** "How do you share data between a producer thread and consumers?" → lock-guarded snapshot getter + atomic run flag.

### Event Recording
- Bounded `std::deque` ring buffer (e.g., 30 samples), thread-safe with a mutex.
- **Interview angle:** "How would you store a rolling window of sensor data?" → fixed-size deque, pop-front/push-back.

### Crash Detection
- `CrashDetector::simulateCrash()` returns a `CrashReport` with random impact force in `[10, 50]`.
- Severity thresholds: `< 20` LOW, `20–35` MEDIUM, `≥ 35` HIGH.
- **Interview angle:** "How do you classify continuous values into discrete levels?" → documented thresholds + enum.

### eCall State Machine
- `ECallState`: `IDLE → TRIGGERED → DIALING → CONNECTED → MSD_TRANSMISSION → VOICE_CALL → CALL_ENDED → IDLE`.
- Every transition is logged.
- **Interview angle:** "Why a state machine?" → explicit lifecycle, easy to extend, observable in logs.

### Communication Architecture
- Current simulator uses direct calls between modules, but the design decision record (**DDR-001**) documents why a **publish–subscribe / Event Bus** is the target architecture.
- **Interview angle:** "Why not just call the recorder directly?" → coupling; new consumers shouldn't require editing the producer.

---

## Common Follow-up Questions & Answers

**Q: Why did you choose publish–subscribe over direct calls?**
A: Direct calls are the fastest but couple the vehicle to every consumer. Adding a new consumer would require editing the vehicle. With an Event Bus, the vehicle just publishes; consumers subscribe independently.

**Q: How do you prevent data races in VehicleSimulator?**
A: All writes to `m_currentData` happen inside a `std::lock_guard<std::mutex>`; reads go through `getCurrentData()`, which takes the same mutex. The run flag is `std::atomic<bool>` so shutdown signaling is lock-free.

**Q: What happens if the recorder buffer is full?**
A: `EventRecorder::record()` calls `pop_front()` when size reaches the configured max, so the buffer always holds the most recent N samples.

**Q: How would you make the severity thresholds configurable?**
A: Inject them via the `CrashDetector` constructor or a config object instead of hard-coding, keeping `determineSeverity()` pure.

**Q: How would you test the eCall state machine?**
A: Replace the hard-coded `sleep_for` delays with an injectable clock/timer, then drive transitions and assert on `m_state` after each step.

---

## One-Line Pitch

> "AutoCore is a modular C++20 crash-recorder and eCall simulator — a producer thread streams vehicle telemetry into a bounded recorder, a crash detector classifies impacts by severity, and an eCall manager walks an explicit state machine — designed with loose coupling and thread safety in mind."

## A pointer to the derived class can be implicitly converted to a pointer to its base class.
so subscriptionIndex_.emplace(id, channel); stores base class pointer.

