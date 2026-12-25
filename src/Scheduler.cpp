#include "Scheduler.hpp"

void Scheduler::schedule(SchedulerEntry entry) {
    entries.push(entry);
}

void Scheduler::pop(void) {
    entries.pop();
}

bool Scheduler::empty(void) const {
    return entries.empty();
}

SchedulerEntry Scheduler::top(void) const {
    return entries.top();
}
