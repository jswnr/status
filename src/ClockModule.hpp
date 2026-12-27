#pragma once

#include "PolledModule.hpp"

class ClockModule : public PolledModule {
public:
    explicit ClockModule(std::string format);
    PollingClock::time_point run() override;
};
