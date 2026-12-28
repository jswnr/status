#include "MemoryModule.hpp"
#include "ScaleUnit.hpp"

#include <chrono>
#include <fstream>
#include <iostream>
#include <sstream>
#include <cmath>
#include <tuple>
#include <vector>

using namespace std::chrono;

std::tuple<long, long> parse_meminfo_(std::ifstream &file)
{
    file.clear();
    file.seekg(0);

    std::string key, unit;
    long long value, total = 0, available = 0;
    while (file >> key >> value >> unit) {
        if (key == "MemTotal:")     total = value;
        if (key == "MemAvailable:") available = value;
        if (total && available)
            break;
    }
    
    if (!total || !available)
        throw std::runtime_error("cannot parse memory info file");

    return {total, available};
}

MemoryModule::MemoryModule(std::string format,
                           std::chrono::seconds interval)
    : PolledModule(std::move(format), interval),
      file_("/proc/meminfo")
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

MemoryUsedModule::MemoryUsedModule(std::string format, bool use_si,
                           std::chrono::seconds interval)
    : PolledModule(std::move(format), interval),
      file_("/proc/meminfo"),
      use_si_(use_si)
{
    if (!file_)
        throw std::runtime_error("cannot open memory info file");

    std::string key, value, unit;
    file_ >> key >> value >> unit;
    auto it = std::find(byteScale_SI.begin(), byteScale_SI.end(), unit);
    default_unit_ = std::distance(byteScale_SI.begin(), it);
}

PollingClock::time_point MemoryUsedModule::run() {

    auto [total, available] = parse_meminfo_(file_);
    double used = total - available;

    if (!use_si_)
        used /= 1.024;

    int multiple = use_si_ ? 1000 : 1024;
    std::vector<std::string> scale = use_si_ ? byteScale_SI : byteScale;

    auto [value, unit] = ScaleUnit(used, multiple, default_unit_, scale.size());

    std::ostringstream oss;
    oss << std::vformat(format_, std::make_format_args(value, scale[unit]));
    block_.text = oss.str();

    const auto steady_now = PollingClock::now();

    return steady_now + interval_;
}
