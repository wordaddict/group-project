#include "simulator.h"
#include "visualization.h"
#include "context_switch.h"
#include <algorithm>

Simulator::Simulator(std::unique_ptr<Scheduler> scheduler,
                     const SimulationConfig& cfg)
    : scheduler_(std::move(scheduler)), cfg_(cfg) {}

Metrics Simulator::run(std::vector<Process>& processes) {
    int time = 0;
    int completed = 0;
    int n = static_cast<int>(processes.size());
    ContextSwitchState cs;

    std::sort(processes.begin(), processes.end(),
              [](const Process& a, const Process& b) {
                  return a.arrival < b.arrival;
              });

    while (completed < n) {
        scheduler_->addArrivedProcesses(processes, time);

        int running_index = scheduler_->selectProcess(processes, time);

        if (running_index != cs.last_running_index) {
            if (cs.last_running_index != -1 && running_index != -1 &&
                cfg_.context_switch_cost > 0) {
                time += cfg_.context_switch_cost;
            }
            if (running_index != -1)
                cs.count++;
            cs.last_running_index = running_index;
        }

        if (running_index == -1) {
            time++;
            continue;
        }

        Process& p = processes[running_index];

        if (p.start_time == -1) {
            p.start_time = time;
            p.response_time = time - p.arrival;
        }

        p.remaining--;
        p.last_run_time = time;

        if (cfg_.verbose) {
            print_step(time, running_index, processes, cs.count);
        }

        time++;

        if (p.remaining == 0) {
            p.finish_time = time;
            completed++;
        }

        scheduler_->onTick(time, running_index, processes);
    }

    return compute_metrics(processes);
}
