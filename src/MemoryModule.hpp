#pragma once

#include "ScheduledModule.hpp"

class MemoryModule : public ScheduledModule {
public:
    SchedulerClock::time_point run() override;
};
