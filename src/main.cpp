#include <iostream>
#include <fstream>
#include <memory>
#include <string>
#include <vector>

#include "simulator.h"
#include "rr.h"
#include "priority.h"
#include "multilevel_queue.h"
#include "mlfq.h"

static void print_usage(const char* prog) {
    std::cout << "Usage:\n"
              << prog << " input.txt --algo [rr|prio-pre|prio-non|mlq|mlfq]"
              << " [--quantum N] [--ctx N] [--verbose]\n";
}

static std::vector<Process> load_processes(const std::string& path) {
    std::ifstream in(path);
    if (!in) {
        throw std::runtime_error("Failed to open input file: " + path);
    }

    int n;
    in >> n;
    std::vector<Process> ps;
    ps.reserve(n);
    for (int i = 0; i < n; ++i) {
        int pid, arrival, burst, prio;
        in >> pid >> arrival >> burst >> prio;
        ps.emplace_back(pid, arrival, burst, prio);
    }
    return ps;
}

int main(int argc, char** argv) {
    if (argc < 3) {
        print_usage(argv[0]);
        return 1;
    }

    std::string input_path = argv[1];
    std::string algo;
    int quantum = 2;
    int ctx_cost = 0;
    bool verbose = false;

    for (int i = 2; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--algo" && i + 1 < argc) {
            algo = argv[++i];
        } else if (arg == "--quantum" && i + 1 < argc) {
            quantum = std::stoi(argv[++i]);
        } else if (arg == "--ctx" && i + 1 < argc) {
            ctx_cost = std::stoi(argv[++i]);
        } else if (arg == "--verbose") {
            verbose = true;
        }
    }

    if (algo.empty()) {
        print_usage(argv[0]);
        return 1;
    }

    try {
        auto processes = load_processes(input_path);

        std::unique_ptr<Scheduler> sched;

        if (algo == "rr") {
            sched = std::make_unique<RoundRobin>(quantum);
        } else if (algo == "prio-pre") {
            sched = std::make_unique<PriorityScheduler>(
                PriorityMode::Preemptive);
        } else if (algo == "prio-non") {
            sched = std::make_unique<PriorityScheduler>(
                PriorityMode::NonPreemptive);
        } else if (algo == "mlq") {
            sched = std::make_unique<MultilevelQueueScheduler>(quantum, 3);
        } else if (algo == "mlfq") {
            sched = std::make_unique<MLFQScheduler>(2, 4, 6);
        } else {
            std::cerr << "Unknown algorithm: " << algo << "\n";
            return 1;
        }

        SimulationConfig cfg;
        cfg.context_switch_cost = ctx_cost;
        cfg.verbose = verbose;

        Simulator sim(std::move(sched), cfg);
        Metrics m = sim.run(processes);

        std::cout << "Average waiting time: " << m.avg_wait << "\n";
        std::cout << "Average turnaround time: " << m.avg_turnaround << "\n";
        std::cout << "Average response time: " << m.avg_response << "\n";

    } catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << "\n";
        return 1;
    }

    return 0;
}
