#include "PollingQueue.hpp"

void PollingQueue::add(PollingEntry entry) {
    entries.push(entry);
}

bool PollingQueue::empty() const {
    return entries.empty();
}

PollingClock::time_point PollingQueue::due() const {
    return entries.top().due;
}

PollingEntry PollingQueue::pop_top() {
    auto entry = entries.top();
    entries.pop();
    return entry;
}
