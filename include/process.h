#pragma once
#include <string>

struct Process {
    int pid;
    int arrival;
    int burst;
    int priority;

    int remaining;
    int start_time = -1;
    int finish_time = -1;
    int response_time = -1;
    int last_run_time = -1;

    Process(int pid_, int arrival_, int burst_, int priority_)
        : pid(pid_), arrival(arrival_), burst(burst_), priority(priority_),
          remaining(burst_) {}
};
