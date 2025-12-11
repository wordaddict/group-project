#pragma once
#include <vector>
#include "process.h"

void print_step(int time, int running_index,
                const std::vector<Process>& processes,
                int context_switches);
