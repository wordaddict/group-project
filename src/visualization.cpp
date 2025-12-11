#include "visualization.h"
#include <iostream>

void print_step(int time, int running_index,
                const std::vector<Process>& processes,
                int context_switches) {
    std::cout << "Time: " << time << "\n";

    std::cout << "CPU: ";
    if (running_index == -1) {
        std::cout << "IDLE\n";
    } else {
        const auto& p = processes[running_index];
        std::cout << "P" << p.pid
                  << " (remaining=" << p.remaining << ")\n";
    }

    std::cout << "Context switches: " << context_switches << "\n\n";
}
