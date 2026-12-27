#pragma once

#include <fstream>

#include "PolledModule.hpp"

class BatteryModule : public PolledModule {
public:
    explicit BatteryModule(std::string format,
                           std::chrono::seconds interval = std::chrono::seconds{1});
    PollingClock::time_point run() override;

private:
    std::ifstream capacity_file_;
    std::ifstream status_file_;
};
