#pragma once

#include "PolledModule.hpp"

class MemoryModule : public PolledModule {
public:
    using PolledModule::PolledModule;
    PollingClock::time_point run() override;
};
