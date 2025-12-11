#pragma once

struct ContextSwitchState {
    int last_running_index = -1;
    int count = 0;
};
