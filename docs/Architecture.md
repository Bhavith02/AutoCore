# AutoCore — System Architecture

## Overview

AutoCore is a C++20 simulator for an automotive **Crash Recorder and eCall (emergency call) system**. It simulates a vehicle generating telemetry data, records that data into a bounded buffer, detects crash events, and drives an eCall state machine (dialing, MSD transmission, voice call, etc.).

The project is structured so each major responsibility lives in its own module, keeping dependencies explicit and the system easy to extend (e.g., adding GNSS and PSAP modules later).

## High-Level Module Diagram

```
                  ┌──────────────────────┐
                  │       main.cpp       │
                  │  (composition root)  │
                  └──────────┬───────────┘
                             │
        ┌────────────────────┼─────────────────────┐
        │                    │                     │
        ▼                    ▼                     ▼
┌───────────────┐    ┌───────────────┐    ┌───────────────┐
│   Vehicle     │    │  EventRecorder│    │ CrashDetector │
│  Simulator    │──▶ │              │    │               │
└───────────────┘    └───────────────┘    └──────┬────────┘
        │                                       │
        │  (produces VehicleData)               ▼
        │                              ┌───────────────┐
        │                              │  ECallManager │
        │                              │  (state machine)│
        │                              └───────────────┘
        │
        ▼
┌───────────────┐
│    Logger     │  (shared utility used by all modules)
└───────────────┘
```

## Module Responsibilities

| Module | Directory | Responsibility |
|--------|-----------|----------------|
| `main` | `src/` | Composition root: wires modules together and drives the simulation loop. |
| `common` | `include/autocore/common/` | Shared `VehicleData`, `CrashReport`, and `CrashSeverity` types. |
| `events` | `include/autocore/events/` | Small typed events such as `CrashEvent` for EventBus delivery. |
| `framework` | `include/autocore/framework/` | Typed EventBus, event channels, interfaces, and RAII subscriptions. |
| `logger` | `include/autocore/logger/` | Public `Logger` declaration; implementation is in `src/common/`. |
| `vehicle` | `include/autocore/vehicle/`, `src/vehicle/` | `VehicleSimulator` API and implementation. |
| `recorder` | `include/autocore/recorder/`, `src/recorder/` | `EventRecorder`: bounded history of vehicle snapshots. |
| `crash` | `include/autocore/crash/`, `src/crash/` | `CrashDetector`: currently simulates impact force and classifies severity. |
| `ecall` | `include/autocore/ecall/`, `src/ecall/` | `ECallManager` and its `ECallState` lifecycle. |
| `gnss` | `src/gnss/` | *(placeholder)* future GNSS/positioning module. |
| `psap` | `src/psap/` | *(placeholder)* future Public Safety Answering Point module. |

## Key Data Types (`include/autocore/common` and `include/autocore/events`)

- **`VehicleData`** — snapshot of vehicle state: `latitude`, `longitude`, `speedKmph`, `heading`, signed `longitudinalAccelerationMps2`, and `timestamp` (ms since epoch).
- **`CrashSeverity`** — `LOW`, `MEDIUM`, `HIGH`.
- **`CrashReport`** — detailed crash result: `timestamp`, `impactForce`, `severity`, plus the `VehicleData` at the moment of impact.
- **`CrashEvent`** — small EventBus notification with `timestamp` and `impact`.
- **`ECallState`** — eCall lifecycle: `IDLE → TRIGGERED → DIALING → CONNECTED → MSD_TRANSMISSION → VOICE_CALL → CALL_ENDED → IDLE`.

## Threading & Concurrency

- **`VehicleSimulator`** owns a dedicated `std::thread` running `simulationLoop()`.
- A `std::atomic<bool> m_running` flag is used for cooperative shutdown (set in `stop()`, checked in the loop).
- A `std::mutex m_mutex` guards `m_currentData` so `getCurrentData()` from the main thread never reads a torn snapshot.
- **`EventRecorder`** guards its `std::deque` with its own mutex, making it safe to call from any thread.
- `CrashDetector` and `ECallManager` are currently used from the main thread only.

## Data Flow (Simulation Run)

1. `VehicleSimulator::start()` launches the telemetry thread.
2. Main loop samples `vehicle.getCurrentData()` every 1 s and calls `recorder.record(data)` (10 iterations).
3. A final `VehicleData` snapshot is taken and `crashDetector.simulateCrash(...)` produces a `CrashReport` with a random impact force in `[10, 50]`.
4. `manager.triggerECall(crashReport)` runs the eCall state machine with timed transitions.
5. `vehicle.stop()` joins the telemetry thread and the program exits.

## Design Principles Followed

- **Single Responsibility** — each module has one clear job.
- **Encapsulation** — internal state (buffers, threads, mutexes) is hidden behind small public interfaces.
- **Loose coupling** — modules exchange data types (`VehicleData`, `CrashReport`, and `CrashEvent`), not each other's internals.
- **Thread safety** — shared mutable state is protected by mutexes / atomics.

## Build & Run

```bash
cd AutoCore
cmake -S . -B build
cmake --build build
./build/autocore
```

The executable target is named `autocore`.

## Planned Extensions

- **GNSS module** (`include/autocore/gnss/`, `src/gnss/`) — richer positioning / sensor fusion.
- **PSAP module** (`include/autocore/psap/`, `src/psap/`) — outbound call handling toward a public safety answering point.
- **Event Bus** — decouple producers (vehicle) from consumers (recorder, detector, analytics) via publish–subscribe (see `DesignDecisions.md`).

