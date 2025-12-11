#pragma once
#include <vector>
#include "scheduler.h"

enum class PriorityMode {
    Preemptive,
    NonPreemptive
};

class PriorityScheduler : public Scheduler {
public:
    explicit PriorityScheduler(PriorityMode mode);

    void addArrivedProcesses(const std::vector<Process>& all,
                             int current_time) override;

    bool hasReady() const override;

    int selectProcess(const std::vector<Process>& all,
                      int current_time) override;

    void onTick(int current_time, int running_index,
                std::vector<Process>& all) override;

private:
    PriorityMode mode_;
    std::vector<bool> ready_flags_;
};
