#pragma once

#include "ScheduledModule.hpp"

class ClockModule : public ScheduledModule {
public:
    explicit ClockModule(std::string format);
    SchedulerClock::time_point run() override;
};
