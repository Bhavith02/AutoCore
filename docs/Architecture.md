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
| `common` | `src/common/` | Shared types (`VehicleData`, `CrashEvent`, `CrashSeverity`) and the `Logger` utility. |
| `vehicle` | `src/vehicle/` | `VehicleSimulator`: background thread that mutates telemetry (speed, heading, lat/lon, timestamp) on a 1 s tick. |
| `recorder` | `src/recorder/` | `EventRecorder`: thread-safe bounded ring buffer (deque) storing recent `VehicleData`. |
| `crash` | `src/crash/` | `CrashDetector`: simulates impact force and classifies crash severity. |
| `ecall` | `src/ecall/` | `ECallManager`: state machine over `ECallState`; `ECallState` enum. |
| `gnss` | `src/gnss/` | *(placeholder)* future GNSS/positioning module. |
| `psap` | `src/psap/` | *(placeholder)* future Public Safety Answering Point module. |

## Key Data Types (`src/common`)

- **`VehicleData`** — snapshot of vehicle state: `latitude`, `longitude`, `speedKmph`, `heading`, `timestamp` (ms since epoch).
- **`CrashSeverity`** — `LOW`, `MEDIUM`, `HIGH`.
- **`CrashEvent`** — full crash record: `timestamp`, `impactForce`, `severity`, plus the `VehicleData` at the moment of impact.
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
3. A final `VehicleData` snapshot is taken and `crashDetector.simulateCrash(...)` produces a `CrashEvent` with a random impact force in `[10, 50]`.
4. `manager.triggerECall(crashEvent)` runs the eCall state machine with timed transitions.
5. `vehicle.stop()` joins the telemetry thread and the program exits.

## Design Principles Followed

- **Single Responsibility** — each module has one clear job.
- **Encapsulation** — internal state (buffers, threads, mutexes) is hidden behind small public interfaces.
- **Loose coupling** — modules talk to each other through plain data types (`VehicleData`, `CrashEvent`), not through each other's internals.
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

- **GNSS module** (`src/gnss/`) — richer positioning / sensor fusion.
- **PSAP module** (`src/psap/`) — outbound call handling toward a public safety answering point.
- **Event Bus** — decouple producers (vehicle) from consumers (recorder, detector, analytics) via publish–subscribe (see `DesignDecisions.md`).

