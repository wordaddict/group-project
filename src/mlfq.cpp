#include "mlfq.h"

MLFQScheduler::MLFQScheduler(int q0, int q1, int q2) {
    quantum_[0] = q0;
    quantum_[1] = q1;
    quantum_[2] = q2;
}

void MLFQScheduler::addArrivedProcesses(const std::vector<Process>& all,
                                        int current_time) {
    if (level_.size() != all.size())
        level_.assign(all.size(), 0);

    for (size_t i = 0; i < all.size(); ++i) {
        if (all[i].arrival == current_time) {
            level_[i] = 0;
            queues_[0].push(static_cast<int>(i));
        }
    }
}

int MLFQScheduler::find_next_level() const {
    for (int l = 0; l < 3; ++l) {
        if (!queues_[l].empty())
            return l;
    }
    return -1;
}

bool MLFQScheduler::hasReady() const {
    return find_next_level() != -1;
}

int MLFQScheduler::selectProcess(const std::vector<Process>& all,
                                 int /*current_time*/) {
    current_level_ = find_next_level();
    if (current_level_ == -1)
        return -1;

    while (!queues_[current_level_].empty()) {
        int idx = queues_[current_level_].front();
        if (all[idx].remaining > 0)
            return idx;
        queues_[current_level_].pop();
    }
    return -1;
}

void MLFQScheduler::onTick(int /*current_time*/, int running_index,
                           std::vector<Process>& all) {
    if (running_index == -1)
        return;

    int l = level_[running_index];
    int q = quantum_[l];
    slice_++;

    if (all[running_index].remaining == 0) {
        slice_ = 0;
        if (!queues_[l].empty() && queues_[l].front() == running_index)
            queues_[l].pop();
        return;
    }

    if (slice_ >= q) {
        slice_ = 0;
        if (!queues_[l].empty() && queues_[l].front() == running_index)
            queues_[l].pop();

        if (l < 2) {
            level_[running_index] = l + 1;
            queues_[l + 1].push(running_index);
        } else {
            queues_[l].push(running_index);
        }
    }
}
