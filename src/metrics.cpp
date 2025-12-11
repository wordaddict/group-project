#include "metrics.h"

Metrics compute_metrics(const std::vector<Process>& processes) {
    Metrics m;
    if (processes.empty()) return m;

    double total_wait = 0;
    double total_turn = 0;
    double total_resp = 0;

    for (const auto& p : processes) {
        int turnaround = p.finish_time - p.arrival;
        int wait = turnaround - p.burst;
        total_wait += wait;
        total_turn += turnaround;
        total_resp += p.response_time;
    }

    int n = static_cast<int>(processes.size());
    m.avg_wait = total_wait / n;
    m.avg_turnaround = total_turn / n;
    m.avg_response = total_resp / n;
    return m;
}
