#pragma once

#include <fstream>

#include "PolledModule.hpp"

class CustomModule : public PolledModule {
public:
    explicit CustomModule(std::string path,
                          std::chrono::seconds interval = std::chrono::seconds{1});
    PollingClock::time_point run() override;
private:
    std::string path_;
};
