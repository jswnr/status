#include "MemoryModule.hpp"

#include <chrono>
#include <fstream>
#include <iostream>
#include <sstream>
#include <cmath>

SchedulerClock::time_point MemoryModule::run() {
    using namespace std::chrono;


    std::ifstream file("/proc/meminfo");
    std::string key, unit;
    long long value, total = 0, available = 0;

    while (file >> key >> value >> unit) {
        if (key == "MemTotal:")     total = value;
        if (key == "MemAvailable:") available = value;
    }
    
    if (!total || !available)
        std::cerr << "Could not parse /proc/meminfo" << std::endl;

    double percent = 100.0 * (total - available) / total;

    std::ostringstream oss;
    oss << std::round(percent) << "%";
    block_.text = oss.str();

    const auto steady_now = SchedulerClock::now();
    return steady_now + seconds{5};
}
