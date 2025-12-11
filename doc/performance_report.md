# Performance Report – CPU Scheduler Simulator

## Metrics Collected

The simulator computes three key performance metrics:
- **Average Waiting Time**: Time processes spend in ready queue
- **Average Turnaround Time**: Total time from arrival to completion
- **Average Response Time**: Time from arrival to first execution

## Algorithm Characteristics

### Round Robin (RR)
- **Strengths**: Fair time allocation, bounded response time
- **Trade-offs**: Higher context switch overhead with small quantum
- **Best for**: Interactive systems requiring fairness

### Priority Scheduling
- **Preemptive**: Lower response time for high-priority processes
- **Non-preemptive**: Lower context switch overhead, potential starvation
- **Best for**: Real-time systems with priority requirements

### Multilevel Queue (MLQ)
- **Strengths**: Separates interactive and batch processes
- **Trade-offs**: Fixed priority assignment, no aging
- **Best for**: Mixed workload environments

### Multilevel Feedback Queue (MLFQ)
- **Strengths**: Adapts to process behavior, prevents starvation
- **Trade-offs**: Complex implementation, parameter tuning required
- **Best for**: General-purpose systems with varied workloads

## Context Switch Impact

Context switch cost directly affects:
- Total execution time (adds overhead per switch)
- Algorithm efficiency (RR and MLFQ more sensitive)
- Throughput (higher cost reduces effective CPU utilization)

## Experimental Considerations

To evaluate performance:
1. Vary quantum sizes for RR/MLFQ
2. Test with different priority distributions
3. Measure impact of context switch cost (0, 1, 2+ time units)
4. Compare metrics across algorithms on same workload
5. Analyze behavior with bursty vs. uniform arrivals
