#include "CPUModule.hpp"
#include "ScaleUnit.hpp"

#include <chrono>
#include <iostream>
#include <sstream>
#include <format>

using namespace std::chrono;

PollingClock::time_point CPULoadModule::run() {
    double avgs[3];
    if (getloadavg(avgs, 3) < 0)
        throw std::runtime_error("cannot get load average");

    std::ostringstream oss;
    oss << std::vformat(format_, std::make_format_args(avgs[0], avgs[1], avgs[2]));
    block_.full_text = oss.str();

    const auto steady_now = PollingClock::now();
    return steady_now + interval_;
}

CPUFreqModule::CPUFreqModule(std::string format,
                           std::chrono::seconds interval)
    : PolledModule(std::move(format), interval),
      file_("/sys/devices/system/cpu/cpu0/cpufreq/scaling_cur_freq")
{
    if (!file_)
        throw std::runtime_error("cannot open cpu frequency file");
}

PollingClock::time_point CPUFreqModule::run() {
    file_.clear();
    file_.seekg(0);

    long khz;
    if(!(file_ >> khz))
        throw std::runtime_error("cannot parse cpu frequency file");

    auto [value, unit] = ScaleUnit(khz, 1000, 0, hertzScale.size());
    std::ostringstream oss;
    oss << std::vformat(format_, std::make_format_args(value, hertzScale[unit]));
    block_.full_text = oss.str();

    const auto steady_now = PollingClock::now();
    return steady_now + interval_;
}
