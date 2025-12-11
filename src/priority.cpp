#include "priority.h"
#include <limits>

PriorityScheduler::PriorityScheduler(PriorityMode mode)
    : mode_(mode) {}

void PriorityScheduler::addArrivedProcesses(const std::vector<Process>& all,
                                            int current_time) {
    if (ready_flags_.size() != all.size())
        ready_flags_.assign(all.size(), false);

    for (size_t i = 0; i < all.size(); ++i) {
        if (!ready_flags_[i] &&
            all[i].arrival <= current_time &&
            all[i].remaining > 0) {
            ready_flags_[i] = true;
        }
    }
}

bool PriorityScheduler::hasReady() const {
    for (bool b : ready_flags_) {
        if (b) return true;
    }
    return false;
}

int PriorityScheduler::selectProcess(const std::vector<Process>& all,
                                     int /*current_time*/) {
    int best_idx = -1;
    int best_prio = std::numeric_limits<int>::max();
    for (size_t i = 0; i < all.size(); ++i) {
        if (ready_flags_[i] && all[i].remaining > 0) {
            if (all[i].priority < best_prio) {
                best_prio = all[i].priority;
                best_idx = static_cast<int>(i);
            }
        }
    }
    return best_idx;
}

void PriorityScheduler::onTick(int /*current_time*/, int running_index,
                               std::vector<Process>& all) {
    if (running_index == -1)
        return;

    if (all[running_index].remaining == 0) {
        ready_flags_[running_index] = false;
    }
}
