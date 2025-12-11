#include "rr.h"

RoundRobin::RoundRobin(int quantum)
    : quantum_(quantum) {}

void RoundRobin::addArrivedProcesses(const std::vector<Process>& all,
                                     int current_time) {
    if (enqueued_.size() != all.size())
        enqueued_.assign(all.size(), false);

    for (size_t i = 0; i < all.size(); ++i) {
        if (!enqueued_[i] &&
            all[i].arrival <= current_time &&
            all[i].remaining > 0) {
            ready_.push(static_cast<int>(i));
            enqueued_[i] = true;
        }
    }
}

bool RoundRobin::hasReady() const {
    return !ready_.empty();
}

int RoundRobin::selectProcess(const std::vector<Process>& all,
                              int /*current_time*/) {
    while (!ready_.empty()) {
        int idx = ready_.front();
        if (all[idx].remaining > 0) {
            return idx;
        } else {
            ready_.pop();
        }
    }
    return -1;
}

void RoundRobin::onTick(int /*current_time*/, int running_index,
                        std::vector<Process>& all) {
    if (running_index == -1)
        return;

    current_slice_++;

    if (all[running_index].remaining == 0) {
        current_slice_ = 0;
        if (!ready_.empty())
            ready_.pop();
        return;
    }

    if (current_slice_ >= quantum_) {
        current_slice_ = 0;
        if (!ready_.empty())
            ready_.pop();
        ready_.push(running_index);
    }
}
