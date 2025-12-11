#pragma once
#include <vector>
#include "process.h"

struct Metrics {
    double avg_wait = 0.0;
    double avg_turnaround = 0.0;
    double avg_response = 0.0;
};

Metrics compute_metrics(const std::vector<Process>& processes);
