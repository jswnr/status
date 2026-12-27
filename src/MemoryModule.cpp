#include "MemoryModule.hpp"

#include <chrono>
#include <fstream>
#include <iostream>
#include <sstream>
#include <cmath>

using namespace std::chrono;
    
MemoryModule::MemoryModule(std::string format,
                           std::chrono::seconds interval)
    : PolledModule(std::move(format), interval),
      file_("/proc/meminfo", std::ios::in)
{
    if (!file_)
        throw std::runtime_error("cannot open memory info file");
}

PollingClock::time_point MemoryModule::run() {
    file_.clear();
    file_.seekg(0);

    std::string key, unit;
    long long value, total = 0, available = 0;
    while (file_ >> key >> value >> unit) {
        if (key == "MemTotal:")     total = value;
        if (key == "MemAvailable:") available = value;
    }
    
    if (!total || !available)
        throw std::runtime_error("cannot parse memory info file");

    double percent = 100.0 * (total - available) / total;

    std::ostringstream oss;
    oss << std::round(percent) << "%";
    block_.text = oss.str();

    const auto steady_now = PollingClock::now();

    return steady_now + interval_;
}
