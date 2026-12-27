#pragma once

#include <chrono>
#include <queue>
#include <vector>

#include "PolledModule.hpp"
#include "PollingClock.hpp"

struct PollingEntry {
    PollingClock::time_point due;
    PolledModule* module;
};

struct Later {
    bool operator()(const PollingEntry& a, const PollingEntry& b) const {
        return a.due > b.due;
    }
};

class PollingQueue {
public:
    void add(PollingEntry entry);
    bool empty() const;
    PollingClock::time_point due() const;
    PollingEntry pop_top();
    
private:
    std::priority_queue<PollingEntry, std::vector<PollingEntry>, Later> entries;
};
