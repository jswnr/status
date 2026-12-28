#pragma once

#include <memory>
#include <string>
#include <vector>

#include "PolledModule.hpp"
#include "PollingQueue.hpp"

class Status {
public:
    Status();
    void run();

private:
    std::vector<std::unique_ptr<PolledModule>> polled_modules_;
    PollingQueue polling_queue_;

    std::string separator_;
};
