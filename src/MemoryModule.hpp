#pragma once

#include <fstream>

#include "PolledModule.hpp"

class MemoryModule : public PolledModule {
public:
    explicit MemoryModule(std::string format,
                          std::chrono::seconds interval = std::chrono::seconds{1});
    PollingClock::time_point run() override;
private:
    std::ifstream file_;
};
