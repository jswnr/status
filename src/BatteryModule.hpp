#pragma once

#include <fstream>

#include "ScheduledModule.hpp"

class BatteryModule : public ScheduledModule {
public:
    explicit BatteryModule(std::string format,
                           std::chrono::seconds interval = std::chrono::seconds{1});
    SchedulerClock::time_point run() override;

private:
    std::ifstream capacity_file_;
    std::ifstream status_file_;
};
