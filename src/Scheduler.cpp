#include "Scheduler.hpp"

void Scheduler::schedule(SchedulerEntry entry) {
    entries.push(entry);
}

bool Scheduler::empty() const {
    return entries.empty();
}

SchedulerClock::time_point Scheduler::due() const {
    return entries.top().due;
}

SchedulerEntry Scheduler::pop_top() {
    auto entry = entries.top();
    entries.pop();
    return entry;
}
