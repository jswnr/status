#pragma once

#include "ScheduledModule.hpp"

class ClockModule : public ScheduledModule {
public:
    using ScheduledModule::ScheduledModule;
    SchedulerClock::time_point run() override;
};
