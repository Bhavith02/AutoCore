# AutoCore — Learning Journal

A running log of concepts, techniques, and lessons learned while building AutoCore. Add entries as the project evolves.

---

## Entry 1 — Project Scaffolding & CMake

**Date:** 2025-08-01

### What I worked on
- Set up the C++20 CMake project, renamed from `CrashRecorderAndEcallSimulator` to **AutoCore**.
- Executable target: `autocore` (previously `crash_sim`).

### What I learned
- `cmake -S . -B build` separates source and build trees cleanly.
- The `project()` name and the executable target name are independent — renaming one does not rename the other.
- After renaming targets, stale build artifacts can hide old binary names; clean `build/` and reconfigure to verify.

### Notes / follow-ups
- Consider adding `CMAKE_EXPORT_COMPILE_COMMANDS` for IDE support.

---

## Entry 2 — Thread Safety with `std::mutex` and `std::atomic`

**Date:** 2025-08-01

### What I worked on
- `VehicleSimulator` runs a background thread producing telemetry every second.
- `EventRecorder` stores a bounded buffer of vehicle snapshots.

### What I learned
- **`std::atomic<bool>`** for the running flag gives lock-free reads/writes and is the idiomatic way to signal a thread to stop.
- **`std::mutex`** protects the shared `VehicleData` snapshot so `getCurrentData()` never reads a torn value.
- A **`std::deque` with `pop_front()` before `push_back()`** is a simple bounded ring buffer.
- Rule of thumb: keep the critical section small — lock only around the shared mutation/read, not around logging.

### Gotchas
- Always `join()` the thread in the destructor (`stop()`), otherwise `std::terminate()` is called on a joinable thread.
- Don't forget `std::lock_guard` is RAII — it unlocks on scope exit.

---

## Entry 3 — State Machines for eCall Lifecycle

**Date:** 2025-08-01

### What I worked on
- `ECallState` enum and `ECallManager::transitionTo()`.

### What I learned
- An enum-based state machine is the simplest way to make a multi-stage process explicit and debuggable.
- Logging each transition (`[Ecall] Transitioned to ...`) makes the flow observable.
- The states mirror a real eCall standard flow: trigger → dial → connect → transmit MSD → voice → end.

### Ideas for later
- Replace hard-coded `sleep_for()` delays with an injectable clock/timer for unit testing.
- Guard against illegal transitions (e.g., a validate step in `transitionTo`).

---

## Entry 4 — Design Reasoning & the Four Questions

**Date:** 2025-08-01

### What I learned
Every design discussion should answer:
1. What problem are we trying to solve?
2. What solutions can we think of?
3. What are the trade-offs of each?
4. Why did we choose this one?

Applied to module communication, we chose **publish–subscribe** over direct calls (tight coupling) and polling (wasted CPU, missed transient events).

### Key vocabulary
- **Coupling** — degree to which one module must know about another to do its job.
- **Dependency Inversion Principle (DIP)** — high-level modules should not depend on low-level modules; both should depend on abstractions.
- **Interfaces** — define a stable contract while allowing implementations to change independently.

---

## Template for Future Entries

```markdown
## Entry N — <Topic Title>

**Date:** YYYY-MM-DD

### What I worked on
- ...

### What I learned
- ...

### Gotchas
- ...

### Notes / follow-ups
- ...
```

