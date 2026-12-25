#pragma once

#include <chrono>

#include "Module.hpp"
#include "SchedulerClock.hpp"

class ScheduledModule : public Module {
public:
    explicit ScheduledModule(std::chrono::seconds interval = std::chrono::seconds{1})
        : interval_(interval) {}
    virtual SchedulerClock::time_point run(void) = 0;

protected:
    std::chrono::seconds interval_;
};
