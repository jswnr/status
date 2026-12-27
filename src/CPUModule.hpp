#pragma once

#include "PolledModule.hpp"

class CPULoadModule : public PolledModule {
public:
    using PolledModule::PolledModule;
    PollingClock::time_point run() override;
};

class CPUFreqModule : public PolledModule {
public:
    using PolledModule::PolledModule;
    PollingClock::time_point run() override;
};
