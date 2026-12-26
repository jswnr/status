#include "Scheduler.hpp"

void Scheduler::schedule(SchedulerEntry entry) {
    entries.push(entry);
}

void Scheduler::pop() {
    entries.pop();
}

bool Scheduler::empty() const {
    return entries.empty();
}

SchedulerEntry Scheduler::top() const {
    return entries.top();
}
