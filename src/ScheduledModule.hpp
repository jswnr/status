#pragma once

#include <chrono>

#include "Module.hpp"
#include "SchedulerClock.hpp"

class ScheduledModule : public Module {
public:
    explicit ScheduledModule(std::string format,
                             std::chrono::seconds interval = std::chrono::seconds{1})
        : Module(std::move(format)), interval_(interval) {}
    virtual SchedulerClock::time_point run() = 0;

protected:
    std::chrono::seconds interval_;
};
