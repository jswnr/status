#pragma once

#include "ScheduledModule.hpp"

class CPULoadModule : public ScheduledModule {
public:
    using ScheduledModule::ScheduledModule;
    SchedulerClock::time_point run() override;
};

class CPUFreqModule : public ScheduledModule {
public:
    using ScheduledModule::ScheduledModule;
    SchedulerClock::time_point run() override;
};
