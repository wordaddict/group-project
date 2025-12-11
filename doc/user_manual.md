# User Manual – CPU Scheduler Simulator

## Building

```bash
make build
```

## Usage

```bash
./scheduler_sim <input_file> --algo <algorithm> [options]
```

### Required Arguments

- `<input_file>`: Path to process input file
- `--algo <algorithm>`: Scheduling algorithm
  - `rr`: Round Robin
  - `prio-pre`: Priority (Preemptive)
  - `prio-non`: Priority (Non-preemptive)
  - `mlq`: Multilevel Queue
  - `mlfq`: Multilevel Feedback Queue

### Optional Arguments

- `--quantum N`: Time quantum for RR/MLQ (default: 2)
- `--ctx N`: Context switch cost in time units (default: 0)
- `--verbose`: Enable step-by-step visualization

## Input File Format

```
<number_of_processes>
<pid> <arrival_time> <burst_time> <priority>
...
```

Example (`sample.txt`):
```
4
1 0 5 1
2 1 3 2
3 2 8 1
4 3 6 3
```

## Example Commands

```bash
# Round Robin with quantum 3
./scheduler_sim sample.txt --algo rr --quantum 3

# Preemptive priority with context switch cost
./scheduler_sim sample.txt --algo prio-pre --ctx 1

# MLFQ with verbose output
./scheduler_sim sample.txt --algo mlfq --verbose

# Full example
./scheduler_sim test/system/inputs/sample_processes.txt --algo rr --quantum 2 --ctx 1 --verbose
```

## Output

The simulator prints:
- Average waiting time
- Average turnaround time
- Average response time

With `--verbose`, each time step shows the running process and context switch count.
