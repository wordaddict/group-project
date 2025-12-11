# CPU Scheduler Simulator

C++17 CPU scheduler simulator for an operating systems project.

Implements:

- Round Robin
- Priority Scheduling (Preemptive and Non-preemptive)
- Multilevel Queue Scheduling
- Multilevel Feedback Queue (MLFQ)
- Dynamic process arrivals
- Context switching cost
- Text-based visualization and metrics

## Build

```sh
make build
```

## Run

```sh
./scheduler_sim test/system/inputs/sample_processes.txt --algo rr --quantum 2 --ctx 1 --verbose
```


presentation slides link: https://gamma.app/docs/Advanced-CPU-Scheduler-Simulator-k35b84s6ynk27uf