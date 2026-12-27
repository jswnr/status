#include "CPUModule.hpp"

#include <chrono>
#include <fstream>
#include <iostream>
#include <sstream>
#include <format>

using namespace std::chrono;

PollingClock::time_point CPULoadModule::run() {
    double avgs[3];
    if (getloadavg(avgs, 3) < 0)
        std::cerr << "failed to get load average" << std::endl;

    std::ostringstream oss;
    oss << std::vformat(format_, std::make_format_args(avgs[0], avgs[1], avgs[2]));
    block_.text = oss.str();

    const auto steady_now = PollingClock::now();
    return steady_now + interval_;
}

PollingClock::time_point CPUFreqModule::run() {
    std::ifstream file("/sys/devices/system/cpu/cpu0/cpufreq/scaling_cur_freq");
    long khz;
    if(!(file >> khz))
        std::cerr << "failed to get cpu frequency" << std::endl;
    khz /= 1000.0;

    std::ostringstream oss;
    oss << std::vformat(format_, std::make_format_args(khz));
    block_.text = oss.str();

    const auto steady_now = PollingClock::now();
    return steady_now + interval_;
}
