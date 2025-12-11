#pragma once
#include <vector>
#include "process.h"

class Scheduler {
public:
    virtual ~Scheduler() = default;

    virtual void addArrivedProcesses(const std::vector<Process>& all,
                                     int current_time) = 0;

    virtual bool hasReady() const = 0;

    virtual int selectProcess(const std::vector<Process>& all,
                              int current_time) = 0;

    virtual void onTick(int current_time, int running_pid_index,
                        std::vector<Process>& all) = 0;
};
