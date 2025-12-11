#pragma once
#include <memory>
#include <vector>
#include "process.h"
#include "scheduler.h"
#include "metrics.h"

struct SimulationConfig {
    int context_switch_cost = 0;
    bool verbose = false;
};

class Simulator {
public:
    Simulator(std::unique_ptr<Scheduler> scheduler,
              const SimulationConfig& cfg);

    Metrics run(std::vector<Process>& processes);

private:
    std::unique_ptr<Scheduler> scheduler_;
    SimulationConfig cfg_;
};
