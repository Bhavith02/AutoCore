# Automotive Framework: Crash Recorder & eCall Simulator

> **Project purpose:** Build a small, well-structured automotive software framework in modern C++ that simulates vehicle signals, records vehicle data, detects crash events, and drives an eCall workflow.
>
> **How to work on this project:** Treat it as an engineering-learning project, not a code-generation exercise. Understand each concept, make design decisions deliberately, implement in small steps, and be able to explain the result.

---

## 1. Project overview

This project is evolving from a simple **Crash Recorder and eCall Simulator** into a small, reusable **automotive framework**.

The goal is not merely to print an eCall sequence. The goal is to practise the architecture and engineering habits used in real embedded and automotive software:

- Clear module responsibilities and low coupling.
- Event-driven communication rather than modules calling each other directly.
- Modern C++ ownership and lifetime management.
- Interfaces and dependency inversion where they provide a real benefit.
- RAII for resource management.
- Type-safe event APIs.
- Testable components and deterministic simulation.
- CMake-based project organisation, compiler warnings, and eventually automated tests.

The project is a simulation and learning framework. It is not production eCall software and does not implement a certified emergency-call stack or a real modem/PSAP interface.

### Intended final demonstration

A simulated vehicle produces signals and vehicle data. The framework records a rolling history, detects a crash, publishes a crash event, and triggers an eCall workflow. The eCall component then simulates the call lifecycle and logs each stage.

An illustrative final console flow could look like:

```text
[Vehicle] Ignition ON
[Vehicle] Vehicle data updated
[Recorder] Recording vehicle data
[CrashDetector] Impact threshold exceeded
[EventBus] CrashEvent published
[ECall] Triggered
[ECall] Dialing...
[ECall] Connected
[ECall] Sending MSD...
[ECall] Voice Communication
[ECall] Call Ended
```

The exact output and module behaviour should emerge from the design; do not hard-code the whole sequence in `main()`.

---

## 2. Learning and implementation philosophy

The project should be built incrementally. The developer (you) writes and understands the code. Copilot is a mentor and reviewer, not an autonomous implementation engine.

### Required teaching workflow

For every new concept or feature, Copilot should:

1. Explain the problem being solved.
2. Explain the underlying C++ or software-design concept in plain language.
3. Explain why the concept is useful in this project.
4. Discuss reasonable alternatives and their trade-offs.
5. Ask you to reason about the design before giving the implementation when the decision is educationally meaningful.
6. Give one small implementation step at a time.
7. Let you write the code.
8. Review your code, point out mistakes directly, and explain why they are mistakes.
9. Ask you to compile or test before moving on.
10. Summarise what was learned and what the next step is.

Do not skip the explanation and jump straight to a finished implementation.

### What Copilot must not do by default

- Do not generate an entire module or rewrite several files at once.
- Do not paste a complete solution before explaining the concepts.
- Do not silently make architectural decisions on the user's behalf.
- Do not introduce design patterns just to make the project look sophisticated.
- Do not over-engineer hypothetical future requirements.
- Do not move to the next step until the current step builds and its behaviour is understood.
- Do not praise incorrect reasoning. Correct misunderstandings clearly and respectfully.

### Preferred pace

Work in small, verifiable increments. A typical unit of work should be one concept, one design decision, or one small code change. After each step, the user should be able to compile and explain what changed.

The user wants first-principles understanding and practical system-engineering skill, not interview-only preparation.

---

## 3. Project architecture and responsibilities

The intended high-level modules are:

| Module | Responsibility |
|---|---|
| `VehicleSimulator` | Produces simulated vehicle signals and vehicle-state data. |
| `EventBus` | Provides decoupled event-based communication between producers and consumers. |
| `EventChannel<Event>` | Manages subscribers and dispatches one specific event type. |
| `Recorder` | Maintains a bounded history of vehicle data, such as a rolling/fixed-size buffer. |
| `CrashDetector` | Analyses vehicle data and determines when a crash condition is detected. |
| `ECall` / `ECallManager` | Owns the eCall workflow and its state transitions. |
| `Logger` | Provides consistent diagnostic logging. |
| `main()` | Creates components, configures dependencies, and starts the simulation. It should not contain the business logic. |

### Architectural principles

**Single responsibility:** Each module should have a clear job. For example, `CrashDetector` detects a crash; it should not implement the eCall call lifecycle.

**Low coupling:** A module should not need to know the concrete identity or number of other modules that consume its output.

**High cohesion:** Related behaviour and data should live together.

**Dependency inversion:** Where an abstraction is useful, high-level behaviour should depend on a contract rather than a concrete implementation.

**Event-driven communication:** A producer publishes an event. Interested consumers subscribe. The producer does not need to know who receives it.

### Intended conceptual flow

```text
                +-------------------+
                |  VehicleSimulator |
                +---------+---------+
                          |
                   vehicle data /
                    vehicle events
                          |
             +------------+-------------+
             |                          |
             v                          v
       +-----------+              +-------------+
       |  Recorder |              |CrashDetector|
       +-----------+              +------+------+
                                         |
                                    CrashEvent
                                         |
                                         v
                                  +-------------+
                                  |  EventBus   |
                                  +------+------+
                                         |
                                  subscribed event
                                         |
                                         v
                                  +-------------+
                                  |    ECall    |
                                  +------+------+
                                         |
                                  eCall lifecycle
                                         |
                                         v
                                     +--------+
                                     | Logger |
                                     +--------+
```

This is a conceptual diagram, not a requirement that every module communicate only through the EventBus. Choose direct dependencies when they are simpler and justified. Avoid turning every function call into an event.

---

## 4. Why an EventBus?

A tightly coupled design might have `VehicleSimulator` call `Recorder`, `CrashDetector`, and `ECall` directly. That means the producer knows about its consumers. Adding or removing a consumer requires changing the producer.

The EventBus provides a middle layer:

- Producers publish events.
- Consumers subscribe to event types they care about.
- Producers do not know the consumers.
- Consumers do not need a direct reference to the producer.
- The bus routes each event to the relevant event channel.

The EventBus is not intended to be a network protocol or a guarantee of durable/reliable delivery. It is an in-process communication mechanism for this simulation. Delivery guarantees, buffering, retries, and persistence are separate design choices that depend on the data and system requirements.

---

## 5. Current implementation status

The project already exists locally at:

```text
~/Bhavith_Project/CrashRecorderAndECallSimulator
```

The user has been implementing and compiling the code in VS Code/WSL2. Preserve the existing project and inspect the actual files before suggesting changes. Do not assume that this README is a substitute for checking the current source.

### Concepts and decisions already covered

- Modern C++ (target C++17 or C++20; inspect the current CMake configuration).
- `main()` should primarily perform construction and wiring.
- Shared event definitions belong in `include/autocore/events/` rather than inside the module that happens to produce them.
- EventBus is independent of `VehicleSimulator`, `Recorder`, and `CrashDetector`.
- The event API is type-specific, e.g. `subscribe<CrashEvent>(callback)`.
- Crash detection and eCall triggering are distinct concepts. A `CrashEvent` means a crash was detected; the eCall module decides what action to take.
- `Subscription` uses RAII so that destroying the subscription removes its callback.
- `Subscription` is intended to be non-copyable and movable.
- A moved-from `Subscription` is left empty/invalid.
- `noexcept` is used for the move operations because the ownership transfer is intended not to throw.
- `IEventBus` exposes the minimal operation needed by `Subscription` (`unsubscribe`), rather than unnecessarily duplicating all templated bus APIs in the interface.
- `IEventChannel` provides the type-erased operation(s) needed by `EventBus`.
- EventBus owns its channels using `std::unique_ptr`; its subscription index stores non-owning pointers to those channels.
- `std::type_index` and `typeid(Event)` identify event types at runtime.
- `dynamic_cast` recovers the matching concrete `EventChannel<Event>` from the type-erased base pointer.
- The user should understand the ownership and lifetime rules, not merely copy these patterns.

### Public header layout

Public headers live under `include/autocore/`, grouped by responsibility. Implementations remain under `src/`; private implementation headers may stay next to their `.cpp` files.

```text
AutoCore/
├── CMakeLists.txt
├── include/
│   └── autocore/
│       ├── common/
│       │   ├── CrashReport.hpp
│       │   └── VehicleData.hpp
│       ├── crash/
│       │   └── CrashDetector.hpp
│       ├── ecall/
│       │   ├── ECallManager.hpp
│       │   └── ECallState.hpp
│       ├── events/
│       │   └── CrashEvent.hpp
│       ├── framework/
│       │   ├── EventBus.hpp
│       │   ├── EventChannel.hpp
│       │   ├── EventTypes.hpp
│       │   ├── IEventBus.hpp
│       │   ├── IEventChannel.hpp
│       │   └── Subscription.hpp
│       ├── logger/
│       │   └── Logger.hpp
│       ├── recorder/
│       │   └── EventRecorder.hpp
│       └── vehicle/
│           └── VehicleSimulator.hpp
├── src/
│   └── ...
├── tests/
│   └── EventBusTests.cpp
└── build/
```

### Event definition

The first shared event was designed to be small and specific:

```cpp
#pragma once

#include <cstdint>

namespace autocore
{

struct CrashEvent
{
    std::uint64_t timestamp;
    float impact;
};

} // namespace autocore
```

Do not add every vehicle signal, GNSS field, eCall setting, or trigger type to `CrashEvent`. Keep an event focused on the fact it communicates. Add fields only when a consumer genuinely needs them.

### EventChannel design

The channel is templated because it handles one concrete event type:

```cpp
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
```

The callback receives `const Event&`, so subscribers cannot modify the event through that reference. The channel stores callbacks by subscription ID. Average lookup/insert/erase complexity for `unordered_map` is O(1); notifying all subscribers is O(n).

The template implementation belongs in the header (or an included implementation file) so the compiler can instantiate it for the event types used by the application.

### Type-erased channel interface

`IEventChannel` is a small non-templated base interface. It exists to allow different `EventChannel<Event>` specialisations to be stored together in one container.

It currently needs a virtual destructor and an `unsubscribe(SubscriptionId)` operation. Publishing is performed after EventBus recovers the concrete `EventChannel<Event>` type with `dynamic_cast`.

### EventBus storage

The current design uses:

```cpp
std::unordered_map<
    std::type_index,
    std::unique_ptr<IEventChannel>
> channels_;

SubscriptionId nextSubscriptionId_{1};

std::unordered_map<
    SubscriptionId,
    IEventChannel*
> subscriptionIndex_;
```

Interpretation:

- `channels_` owns each concrete channel through `unique_ptr`.
- The map key identifies the event type.
- `subscriptionIndex_` maps a subscription ID to the channel that contains its callback.
- The pointers in `subscriptionIndex_` are non-owning. They must never outlive the channels they point to.
- Subscription IDs only need to be unique within a given EventBus instance because a `Subscription` also retains the owning bus pointer.

The intended subscribe flow:

1. Validate the callback.
2. Allocate a subscription ID.
3. Find or create the channel for `Event`.
4. Recover the typed channel.
5. Register the callback.
6. Add the ID-to-channel entry in `subscriptionIndex_`.
7. Return a `Subscription` containing the bus and ID.

The intended unsubscribe flow:

1. Ignore an invalid ID.
2. Find the ID in `subscriptionIndex_`.
3. Get the channel pointer.
4. Call the channel's virtual `unsubscribe(id)`.
5. Erase the ID from `subscriptionIndex_`.

The intended publish flow:

1. Determine `std::type_index(typeid(Event))`.
2. Find the corresponding channel.
3. If no channel exists, return without doing anything.
4. Recover `EventChannel<Event>*` using `dynamic_cast`.
5. If the cast succeeds, call `channel->publish(event)`.

### Subscription / RAII

`Subscription` is a small lifetime-management object. It stores:

- A pointer to the owning `IEventBus`.
- A `SubscriptionId`.

Its destructor calls `owner_->unsubscribe(id_)` when valid. Copying is disabled to prevent two objects from believing they own the same subscription. Moving transfers ownership and invalidates the source.

The key invariant is:

```text
valid subscription   = owner != nullptr AND id != InvalidSubscription
empty subscription   = owner == nullptr AND id == InvalidSubscription
```

Move assignment must first release the destination's current subscription (if any), then take the source's owner and ID, and finally invalidate the source.

**Important lifetime issue to revisit:** A raw `IEventBus*` means the EventBus must outlive every `Subscription` created from it. If a Subscription is destroyed after its EventBus has already been destroyed, its destructor would dereference a dangling pointer. The current simple design therefore needs a clearly documented lifetime rule and tests. Later, evaluate safer lifetime strategies (for example, shared control state/weak ownership) only if the project needs to support subscriptions outliving the bus. Do not casually add shared ownership without understanding the trade-offs.

---

## 6. Immediate next steps

Continue from the actual state of the VS Code workspace. The last discussed implementation step was adding `EventBus::publish()` using `typeid`, `channels_.find()`, `dynamic_cast`, and `channel->publish(event)`. First inspect whether that code has already been added and whether it compiles.

### Milestone 1 — Finish and verify EventBus

1. Inspect `EventBus.hpp`, `EventChannel.hpp`, `IEventChannel.hpp`, `IEventBus.hpp`, `Subscription.hpp`, and `EventTypes.hpp`.
2. Check that `EventBus::publish(const Event&)` is declared and defined.
3. Check that `EventChannel<Event>::publish()` dispatches to each registered callback.
4. Compile before making unrelated changes.
5. Fix compiler errors one at a time and explain the root cause.

### Milestone 2 — Test the EventBus behaviour

Create small tests or a temporary focused test program. Do not test only the happy path.

Test at least:

- Publish an event when no channel/subscriber exists: it should safely do nothing.
- One subscriber receives the correct event.
- Two subscribers to the same event both receive it.
- A subscriber to `CrashEvent` does not receive an unrelated event type.
- Destroying a `Subscription` removes its callback.
- Moving a `Subscription` transfers ownership; the moved-from object must not unsubscribe it.
- Move-assigning over an existing subscription releases the destination's previous subscription.
- An invalid/default subscription is safe to destroy.
- An empty callback is rejected safely according to the chosen API contract.

Prefer repeatable unit tests over relying permanently on `main()` as a test harness. If a test framework is not yet configured, begin with a small deterministic test executable and later evaluate a lightweight test framework.

### Milestone 3 — Review EventBus edge cases

Do not over-engineer prematurely, but record and reason about these issues:

**Callback changes during publish:** A callback may subscribe or unsubscribe while the channel is iterating its `unordered_map`. That can invalidate iteration or produce unclear semantics. Decide and document the intended rule. A reasonable future rule is: subscribers present at the start of a publish receive that event; subscription changes take effect on the next publish. Implement a safe strategy only after understanding the problem.

**Callback exceptions:** Decide whether one throwing callback stops dispatch, whether exceptions are caught and logged, or whether callbacks are required not to throw. Make the policy explicit; do not silently swallow errors.

**ID overflow:** The monotonically increasing ID counter can theoretically wrap. It is not an immediate simulation concern, but the implementation should not accidentally issue `InvalidSubscription` or collide with a live ID if overflow is handled.

**Channel lifetime:** EventBus owns channels. Do not erase a channel while `subscriptionIndex_` still contains pointers to it.

**Bus/subscription lifetime:** Ensure the EventBus outlives its subscriptions under the current raw-pointer design, or redesign the ownership mechanism deliberately.

**Thread safety:** The current maps and callbacks are not thread-safe. Treat the first version as single-threaded. Do not add mutexes until there is a real concurrency requirement and a clear callback/reentrancy policy.

### Milestone 4 — Add the vehicle data model and simulator

Before coding, decide what a minimal simulated vehicle state contains. Keep it realistic enough to support recording and crash detection, but avoid modelling an entire vehicle.

Potential initial signals/data:

- Timestamp.
- Vehicle speed.
- Longitudinal acceleration / deceleration.
- Ignition state.
- Optional position or GNSS snapshot if useful to the later eCall/MSD demonstration.

Decide which values are ordinary state snapshots and which changes deserve events. Do not publish an event for every field without a reason.

`VehicleSimulator` should generate deterministic, controllable scenarios. Include normal driving and a crash scenario. A deterministic simulation makes tests reproducible.

### Milestone 5 — Implement Recorder

The Recorder should maintain a fixed-capacity or rolling buffer of recent vehicle data.

Learn and decide:

- Why a bounded buffer is useful in embedded systems.
- Whether to use `std::array`, `std::vector` with a capacity policy, or a ring-buffer implementation.
- What happens when the buffer fills.
- Whether the oldest sample is overwritten or recording stops.
- How the crash detector or eCall workflow can retrieve the pre-crash history.
- How to avoid unnecessary dynamic allocation if a fixed-capacity design is selected.

Keep recording separate from crash detection.

### Milestone 6 — Implement CrashDetector

The CrashDetector should analyse vehicle samples/signals and identify a crash condition based on a deliberately simple, documented simulation rule.

For example, an acceleration/impact threshold can be used for the first version. Do not present this as a real-world validated crash algorithm.

When a crash is detected:

- Create a `CrashEvent` containing only the crash-specific information agreed by the design.
- Publish it through the EventBus.
- Avoid directly invoking the ECall implementation.

Consider duplicate detection/debounce so a single simulated impact does not generate repeated crash events.

### Milestone 7 — Implement ECall workflow

The eCall module subscribes to `CrashEvent`. It owns the eCall state machine and lifecycle.

A possible simplified state sequence:

```text
Idle
  |
  v
Triggered
  |
  v
Dialing
  |
  v
Connected
  |
  v
Sending MSD
  |
  v
Voice Communication
  |
  v
Call Ended
```

Keep crash detection separate from eCall trigger policy. In a later extension, consider manual trigger versus automatic trigger as eCall-domain concepts rather than fields on `CrashEvent`.

For the first simulation, modem/network/PSAP behaviour is mocked. Do not imply that a real emergency call is made.

### Milestone 8 — Logging and integration

Add a Logger with a consistent format and appropriate levels (for example, INFO, WARNING, ERROR, DEBUG). Decide whether modules receive a logger dependency or use a small shared logging abstraction. Avoid global mutable state unless there is a strong reason.

Integrate the components in `main()`:

- Construct the EventBus.
- Construct the logger and modules.
- Register subscriptions.
- Connect required dependencies.
- Start a deterministic vehicle scenario.
- Allow the event flow to drive the rest of the system.

`main()` should be composition and startup code, not a second implementation of the modules.

### Milestone 9 — Quality and portfolio readiness

After the main flow works:

- Add unit tests for important modules and EventBus edge cases.
- Use CMake targets cleanly (library/framework, simulator executable, tests).
- Enable useful compiler warnings.
- Keep headers self-contained.
- Use `const`, references, value semantics, and RAII appropriately.
- Run static analysis where available.
- Add architecture and usage documentation.
- Add a clear build/run section to this README.
- Use meaningful, focused Git commits.
- Review the code as if another engineer will maintain it.

---

## 7. Definition of done: final project

The project is complete when it demonstrates all of the following:

1. **A clear architecture:** each module has a well-defined responsibility.
2. **A working event framework:** typed subscribe/publish, multiple subscribers, and safe RAII unsubscription.
3. **A vehicle simulator:** can generate normal and crash scenarios deterministically.
4. **A recorder:** stores a bounded rolling history of vehicle data.
5. **A crash detector:** detects the simulated crash condition and publishes a `CrashEvent`.
6. **An eCall workflow:** reacts to the crash event and executes a clearly modelled call lifecycle.
7. **Logging:** gives useful visibility into the sequence and failures.
8. **Tests:** validate core behaviour and important edge cases.
9. **Build system:** a clean CMake build with understandable targets.
10. **Explainability:** you can explain the architecture, ownership, event dispatch, RAII, interfaces, complexity, and trade-offs without relying on memorised code.

### Stretch goals (only after the core is solid)

- Manual eCall trigger.
- Ignition and vehicle-state events.
- GNSS snapshot and a simplified MSD representation.
- Configurable crash thresholds.
- A state-machine implementation for eCall.
- Thread-safe event dispatch, if justified by a real concurrency model.
- Replay of recorded vehicle data.
- A simulated modem adapter behind an interface.
- More rigorous testing and static analysis.

Do not pursue stretch goals at the expense of understanding and testing the core system.

---

## 8. GitHub Copilot instructions — paste into Copilot Chat

Use this as the standing instruction for Copilot while working in this repository:

```text
You are my C++ engineering mentor for this repository. Read README.md first, then inspect the existing source files before proposing changes.

I am building a modern C++ automotive framework: a vehicle simulator, EventBus/event channels, rolling recorder, crash detector, eCall workflow, and logger. The aim is to learn real software and embedded-system engineering, not just to produce code.

IMPORTANT TEACHING RULES:
1. Do not act as an autonomous code generator. Act as a patient but technically rigorous mentor.
2. Explain the concept and the problem it solves before asking me to implement it.
3. Explain why the design fits this project, what alternatives exist, and the trade-offs.
4. When a meaningful design decision exists, ask me what I think first. Correct my reasoning directly if it is wrong.
5. Give me one small step at a time. Tell me exactly which file and which small change to make, but let me write the code.
6. Do not rewrite whole files or generate entire modules unless I explicitly ask.
7. Do not move ahead until I have compiled/tested the current step and shared the result.
8. When reviewing my code, identify correctness problems, lifetime/ownership bugs, coupling, and maintainability issues. Explain the reason, not just the fix.
9. Prefer modern C++17/20, RAII, clear ownership, const-correctness, and simple designs.
10. Do not introduce patterns or abstractions without explaining the concrete need.
11. Avoid over-engineering. Record future concerns, but solve only what the current milestone needs.
12. Keep the existing architecture and decisions in README.md unless you explain why a change is justified and get my agreement.
13. Do not assume the source code exactly matches README.md. Inspect the current workspace and treat the code as the source of truth.
14. At the beginning of a new session, summarise the current implementation state from the repository, identify the next incomplete milestone, and propose only the next small step.

MY LEARNING PREFERENCE:
Teach from first principles with practical examples. I want to understand why a design works, alternatives, consequences, and how it maps to real embedded/automotive software. Do not make this interview preparation only. I want to become capable of designing and implementing systems independently.

CURRENT NEXT TASK:
Inspect the EventBus implementation. The last active task was implementing EventBus::publish(const Event&) using typeid(Event), channels_.find(), dynamic_cast<EventChannel<Event>*>(), and channel->publish(event). Verify it compiles. Then help me build focused tests for subscribe, publish, multiple subscribers, event-type isolation, RAII unsubscribe, and move semantics before expanding the framework.
```

---

## 9. Working agreement and progress tracking

At the end of each meaningful session, update this README's **Current status / next step** section with:

- What was implemented.
- Which files changed.
- What was compiled or tested.
- Any design decision made and why.
- Known issues or deferred questions.
- The single next step.

Do not mark a feature complete merely because code was written; it should compile and have behaviour verified.

### Current status / next step

- [x] Typed EventBus subscribe, publish, and unsubscribe.
- [x] RAII `Subscription` ownership, move construction, and move assignment.
- [x] GoogleTest/CTest setup and tests for dispatch, type isolation, RAII, and moves.
- [x] Snapshot callback dispatch: subscription changes during dispatch apply to the next publish.
- [x] Explicit policies: empty callbacks throw `std::invalid_argument`; callback exceptions propagate immediately.
- [x] Organize public headers under `include/autocore/` and implementations under `src/`.
- [x] Add signed longitudinal acceleration to `VehicleData` and initialize it to zero.
- [ ] Replace the thread-based random simulator with deterministic step/scenario input.
- [ ] Make crash detection use vehicle measurements and publish `CrashEvent`.
- [ ] Connect Recorder and ECallManager through the intended event flow.
- [ ] Add focused module and end-to-end tests; polish CMake targets and documentation.

**Immediate next action:** design and implement one deterministic simulator step, then compile and test it before integrating other modules.
