# AutoCore — Design Decisions

This document records the "why" behind the major design choices in AutoCore. Each record follows the four-question format:

1. **What problem are we trying to solve?**
2. **What solutions can we think of?**
3. **What are the trade-offs of each?**
4. **Why did we choose this one?**

---

## DDR-001: Module Communication — Publish–Subscribe (Event Bus)

**Status:** Planned / Draft (initially evaluated; current simulator still uses direct calls)

### 1. Problem

Vehicle data is generated periodically and must be consumed by multiple independent modules (Recorder, CrashDetector, Logger, Analytics, etc.).

### 2. Options Considered

**Option 1 — Direct function calls**
- Vehicle calls every consumer directly.
- *Pros:* Fastest possible C++ communication; simple to understand.
- *Cons:* Tight coupling; every new module requires changes to Vehicle; hard to maintain as the system grows.

**Option 2 — Shared state with polling**
- Vehicle updates shared data; consumers query it periodically.
- *Pros:* Vehicle is unaware of consumers; simple implementation.
- *Cons:* Wasted CPU cycles from polling; transient events can be missed; inconsistent behavior due to differing poll rates.

**Option 3 — Publish–Subscribe (Selected)**
- Vehicle publishes events to a communication layer; interested modules subscribe and receive notifications.
- *Pros:* Loose coupling; no unnecessary polling; easy to add/remove consumers; scales well.
- *Cons:* More complex implementation; requires an Event Bus framework; event-flow debugging is harder.

### 3. Decision

Implement a **publish–subscribe architecture using an Event Bus**.

### 4. Consequences

- Vehicle only produces data; consumers are independent.
- New modules can be added without modifying Vehicle.
- Communication logic is centralized in one framework component.

---

## DDR-002: Vehicle Telemetry Thread + Mutex-Protected Snapshot

**Status:** Implemented

### 1. Problem

The vehicle must continuously generate telemetry without blocking the main simulation flow, while the main thread reads consistent snapshots.

### 2. Options Considered

**Option A — Single-threaded loop in `main`**
- Simple but the simulation would stall during any slow consumer (e.g., eCall sleep transitions).

**Option B — Background thread with shared state (Selected)**
- `VehicleSimulator` runs a dedicated `std::thread`.
- Snapshot reads are protected by a `std::mutex`; shutdown is signaled with `std::atomic<bool>`.

### 3. Decision

Use a **background thread** owned by `VehicleSimulator`, guarded by a mutex.

### 4. Consequences

- Main thread never blocks on telemetry generation.
- Reading a snapshot is `O(1)` and thread-safe.
- Added complexity: must manage thread lifetime and avoid data races (mutex + atomic).

---

## DDR-003: Bounded Ring Buffer for Event Recording

**Status:** Implemented

### 1. Problem

Keep only the most recent N vehicle samples in memory; older samples should be evicted.

### 2. Options Considered

**Option 1 — Unbounded container (e.g., `std::vector` grow-without-limit)**
- Simplest, but memory grows forever in long runs.

**Option 2 — Bounded deque (Selected)**
- `EventRecorder` uses a `std::deque` with a max size; when full, `pop_front()` before `push_back()`.
- O(1) push/pop at both ends; thread-safe via internal mutex.

### 3. Decision

Use a **bounded `std::deque`** configured with a buffer size (e.g., 30 samples).

### 4. Consequences

- Fixed memory footprint.
- Recorder API stays small: `record()` and `getRecordedData()`.
- Consumers receive only the latest window of data — appropriate for post-crash forensics.

---

## DDR-004: Crash Severity Classification Thresholds

**Status:** Implemented

### 1. Problem

Convert a raw impact force into a discrete severity level that drives downstream behavior (eCall priority, alerting).

### 2. Options Considered

**Option 1 — Continuous score stored as a double**
- Flexible but forces every consumer to invent its own thresholds.

**Option 2 — Discrete enum with fixed thresholds (Selected)**
- `CrashSeverity` enum: `LOW`, `MEDIUM`, `HIGH`.
- `CrashDetector::determineSeverity()` maps force:
  - `< 20` → `LOW`
  - `20–35` → `MEDIUM`
  - `≥ 35` → `HIGH`

### 3. Decision

Use a **discrete `CrashSeverity` enum** with documented thresholds.

### 4. Consequences

- Single source of truth for severity mapping.
- Easy to switch/compare in `ECallManager` later.
- Thresholds are hard-coded today; should be made configurable if requirements change.

---

## DDR-005: ECall State Machine

**Status:** Implemented

### 1. Problem

An eCall flow has a well-defined lifecycle (trigger → dial → connect → transmit MSD → voice call → end). We need explicit, observable state transitions.

### 2. Options Considered

**Option 1 — Boolean flags / ad-hoc branching in `ECallManager`**
- Fast to write, but transition logic becomes unreadable and hard to extend.

**Option 2 — Explicit state machine (Selected)**
- `ECallState` enum + `transitionTo()` helper.
- Each transition is logged via `Logger`.
- `triggerECall()` walks `IDLE → TRIGGERED → DIALING → CONNECTED → MSD_TRANSMISSION → VOICE_CALL → CALL_ENDED → IDLE` with simulated time delays.

### 3. Decision

Use an **explicit state machine** with a dedicated enum and logged transitions.

### 4. Consequences

- Lifecycle is visible in code and in logs.
- New states (e.g., `CANCELLED`, `FAILED`) can be added without restructuring callers.
- Delays are hard-coded (`sleep_for`) — future work should inject a clock for testability.

---

## DDR-006: Logger as Static Utility

**Status:** Implemented

### 1. Problem

Multiple modules need a consistent way to print status information.

### 2. Options Considered

**Option 1 — `std::cout` scattered everywhere**
- Works, but inconsistent formatting and hard to redirect globally.

**Option 2 — Static `Logger` class (Selected)**
- `Logger::log(const std::string&)` wraps `std::cout`.
- Single point of control for output formatting; easy to swap to a file/serial logger later.

### 3. Decision

Centralize console output in a **static `Logger` utility**.

### 4. Consequences

- Consistent log format across modules.
- Easy to add timestamps/levels later.
- Static class means no state to manage; acceptable for a simulator.

