#include "multilevel_queue.h"

MultilevelQueueScheduler::MultilevelQueueScheduler(int rr_quantum,
                                                   int high_priority_threshold)
    : quantum_(rr_quantum),
      threshold_(high_priority_threshold) {}

void MultilevelQueueScheduler::addArrivedProcesses(
    const std::vector<Process>& all, int current_time) {

    if (enqueued_.size() != all.size())
        enqueued_.assign(all.size(), false);

    for (size_t i = 0; i < all.size(); ++i) {
        if (!enqueued_[i] &&
            all[i].arrival <= current_time &&
            all[i].remaining > 0) {
            if (all[i].priority <= threshold_) {
                high_q_.push(static_cast<int>(i));
            } else {
                low_q_.push(static_cast<int>(i));
            }
            enqueued_[i] = true;
        }
    }
}

bool MultilevelQueueScheduler::hasReady() const {
    return !high_q_.empty() || !low_q_.empty();
}

int MultilevelQueueScheduler::selectProcess(const std::vector<Process>& all,
                                            int /*current_time*/) {
    while (!high_q_.empty()) {
        int idx = high_q_.front();
        if (all[idx].remaining > 0)
            return idx;
        high_q_.pop();
    }

    while (!low_q_.empty()) {
        int idx = low_q_.front();
        if (all[idx].remaining > 0)
            return idx;
        low_q_.pop();
    }

    return -1;
}

void MultilevelQueueScheduler::onTick(int /*current_time*/, int running_index,
                                      std::vector<Process>& all) {
    if (running_index == -1)
        return;

    if (!high_q_.empty() && running_index == high_q_.front()) {
        slice_++;
        if (all[running_index].remaining == 0) {
            slice_ = 0;
            high_q_.pop();
        } else if (slice_ >= quantum_) {
            slice_ = 0;
            high_q_.pop();
            high_q_.push(running_index);
        }
    } else {
        if (!low_q_.empty() && running_index == low_q_.front()) {
            if (all[running_index].remaining == 0) {
                low_q_.pop();
            }
        }
    }
}
