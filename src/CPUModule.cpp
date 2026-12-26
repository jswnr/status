#include "CPUModule.hpp"

#include <chrono>
#include <iostream>
#include <sstream>
#include <format>

using namespace std::chrono;

SchedulerClock::time_point CPULoadModule::run() {
    double avgs[3];
    if (getloadavg(avgs, 3) < 0)
        std::cerr << "Failed to get load average" << std::endl;

    std::ostringstream oss;
    oss << std::vformat(format_, std::make_format_args(avgs[0], avgs[1], avgs[2]));
    block_.text = oss.str();

    const auto steady_now = SchedulerClock::now();
    return steady_now + interval_;
}
