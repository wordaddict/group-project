#pragma once
#include <queue>
#include "scheduler.h"

class RoundRobin : public Scheduler {
public:
    explicit RoundRobin(int quantum);

    void addArrivedProcesses(const std::vector<Process>& all,
                             int current_time) override;

    bool hasReady() const override;

    int selectProcess(const std::vector<Process>& all,
                      int current_time) override;

    void onTick(int current_time, int running_index,
                std::vector<Process>& all) override;

private:
    int quantum_;
    int current_slice_ = 0;
    std::queue<int> ready_;
    std::vector<bool> enqueued_;
};
