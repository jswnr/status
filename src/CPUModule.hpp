#pragma once

#include <fstream>

#include "PolledModule.hpp"

class CPULoadModule : public PolledModule {
public:
    using PolledModule::PolledModule;
    PollingClock::time_point run() override;
};

class CPUFreqModule : public PolledModule {
public:
    PollingClock::time_point run() override;
    explicit CPUFreqModule(std::string format,
                           std::chrono::seconds interval = std::chrono::seconds{1});
private:
    std::ifstream file_;
    long max_freq_;
    long min_freq_;
};
