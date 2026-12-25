#pragma once

#include "ScheduledModule.hpp"

class ClockModule : public ScheduledModule {
public:
    SchedulerClock::time_point run() override;
};
