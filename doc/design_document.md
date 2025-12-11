# Design Document – CPU Scheduler Simulator

## Architecture Overview

The simulator follows an object-oriented design with a clear separation between scheduling algorithms, simulation logic, and metrics computation.

## Core Components

### 1. Process Model (`process.h`)
- Represents a process with PID, arrival time, burst time, and priority
- Tracks runtime state: remaining time, start/finish times, response time
- Immutable initial values; mutable runtime tracking fields

### 2. Scheduler Interface (`scheduler.h`)
- Abstract base class defining the scheduling contract
- Four key methods: `addArrivedProcesses()`, `hasReady()`, `selectProcess()`, `onTick()`
- Enables polymorphic scheduler implementations

### 3. Scheduler Implementations
- **RoundRobin**: Time-sliced scheduling with configurable quantum
- **PriorityScheduler**: Supports both preemptive and non-preemptive modes
- **MultilevelQueueScheduler**: Two-level queue (high/low priority) with RR for high priority
- **MLFQScheduler**: Three-level feedback queue with aging mechanism

### 4. Simulator (`simulator.h`, `simulator.cpp`)
- Orchestrates the simulation loop
- Manages time progression, context switching, and process lifecycle
- Integrates scheduler, visualization, and metrics computation

### 5. Metrics (`metrics.h`)
- Computes average waiting time, turnaround time, and response time
- Calculated post-simulation from process completion data

## Design Patterns

- **Strategy Pattern**: Scheduler implementations are interchangeable via base class pointer
- **Template Method**: Simulator defines simulation algorithm; schedulers customize selection logic
- **State Tracking**: Processes maintain their own state; schedulers manage ready queues

## Data Flow

1. Processes loaded from input file → sorted by arrival time
2. Simulation loop: add arrivals → select process → execute → update state
3. Context switches tracked and applied when process changes
4. Metrics computed after all processes complete
