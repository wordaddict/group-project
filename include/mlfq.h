#pragma once
#include <queue>
#include <array>
#include "scheduler.h"

class MLFQScheduler : public Scheduler {
public:
    MLFQScheduler(int q0, int q1, int q2);

    void addArrivedProcesses(const std::vector<Process>& all,
                             int current_time) override;

    bool hasReady() const override;

    int selectProcess(const std::vector<Process>& all,
                      int current_time) override;

    void onTick(int current_time, int running_index,
                std::vector<Process>& all) override;

private:
    std::array<int,3> quantum_;
    std::array<std::queue<int>,3> queues_;
    std::vector<int> level_;
    int current_level_ = 0;
    int slice_ = 0;

    int find_next_level() const;
};
