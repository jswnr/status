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
    void pop();
    bool empty() const;
    SchedulerEntry top() const;
    
private:
    std::priority_queue<SchedulerEntry, std::vector<SchedulerEntry>, Later> entries;
};
