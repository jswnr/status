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

class MemoryUsedModule : public PolledModule {
public:
    explicit MemoryUsedModule(std::string format, bool use_si, 
                          std::chrono::seconds interval = std::chrono::seconds{1});
    PollingClock::time_point run() override;
private:
    std::ifstream file_;
    int default_unit_;
    bool use_si_;
};
