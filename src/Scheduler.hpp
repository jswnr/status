#pragma once

#include <chrono>
#include <queue>
#include <vector>

#include "ScheduledModule.hpp"
#include "SchedulerClock.hpp"

struct SchedulerEntry {
    SchedulerClock::time_point due;
    ScheduledModule* module;
};

struct Later {
    bool operator()(const SchedulerEntry& a, const SchedulerEntry& b) const {
        return a.due > b.due;
    }
};

class Scheduler {
public:
    void schedule(SchedulerEntry entry);
    void pop(void);
    bool empty(void) const;
    SchedulerEntry top(void) const;
    
private:
    std::priority_queue<SchedulerEntry, std::vector<SchedulerEntry>, Later> entries;
};
