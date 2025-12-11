#pragma once
#include <queue>
#include "scheduler.h"

class MultilevelQueueScheduler : public Scheduler {
public:
    MultilevelQueueScheduler(int rr_quantum, int high_priority_threshold);

    void addArrivedProcesses(const std::vector<Process>& all,
                             int current_time) override;

    bool hasReady() const override;

    int selectProcess(const std::vector<Process>& all,
                      int current_time) override;

    void onTick(int current_time, int running_index,
                std::vector<Process>& all) override;

private:
    int quantum_;
    int threshold_;
    int slice_ = 0;
    std::queue<int> high_q_;
    std::queue<int> low_q_;
    std::vector<bool> enqueued_;
};
