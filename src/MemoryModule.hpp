#pragma once

#include "ScheduledModule.hpp"

class MemoryModule : public ScheduledModule {
public:
    using ScheduledModule::ScheduledModule;
    SchedulerClock::time_point run() override;
};
