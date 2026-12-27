#pragma once

#include <chrono>

#include "Module.hpp"
#include "PollingClock.hpp"

class PolledModule : public Module {
public:
    explicit PolledModule(std::string format,
                             std::chrono::seconds interval = std::chrono::seconds{1})
        : Module(std::move(format)), interval_(interval) {}
    virtual PollingClock::time_point run() = 0;

protected:
    std::chrono::seconds interval_;
};
