# API Reference – CPU Scheduler Simulator

## Core Classes

### `Process`
```cpp
struct Process {
    int pid, arrival, burst, priority;  // Initial values
    int remaining, start_time, finish_time, response_time, last_run_time;
    Process(int pid_, int arrival_, int burst_, int priority_);
};
```
Represents a process with scheduling attributes and runtime tracking.

### `Scheduler` (Abstract Base Class)
```cpp
class Scheduler {
    virtual void addArrivedProcesses(const std::vector<Process>& all, int current_time) = 0;
    virtual bool hasReady() const = 0;
    virtual int selectProcess(const std::vector<Process>& all, int current_time) = 0;
    virtual void onTick(int current_time, int running_pid_index, std::vector<Process>& all) = 0;
};
```
Interface for all scheduling algorithms. Returns process index (-1 if idle).

### `RoundRobin`
```cpp
explicit RoundRobin(int quantum);
```
Time-sliced scheduler with fixed quantum.

### `PriorityScheduler`
```cpp
explicit PriorityScheduler(PriorityMode mode);  // Preemptive or NonPreemptive
```
Priority-based scheduler with configurable preemption.

### `MultilevelQueueScheduler`
```cpp
MultilevelQueueScheduler(int rr_quantum, int high_priority_threshold);
```
Two-level queue: high priority (RR), low priority (FCFS).

### `MLFQScheduler`
```cpp
MLFQScheduler(int q0, int q1, int q2);  // Quantum values for 3 levels
```
Multilevel feedback queue with process promotion/demotion.

### `Simulator`
```cpp
Simulator(std::unique_ptr<Scheduler> scheduler, const SimulationConfig& cfg);
Metrics run(std::vector<Process>& processes);
```
Executes simulation and returns performance metrics.

### `Metrics`
```cpp
struct Metrics {
    double avg_wait, avg_turnaround, avg_response;
};
Metrics compute_metrics(const std::vector<Process>& processes);
```
Performance statistics computed from completed processes.

### `SimulationConfig`
```cpp
struct SimulationConfig {
    int context_switch_cost = 0;
    bool verbose = false;
};
```
Configuration for simulation behavior.

## Utility Functions

- `void print_step(int time, int running_index, const std::vector<Process>& processes, int context_switches)`: Verbose output visualization
- `struct ContextSwitchState`: Tracks context switch count and last running process
