#include "CPULoad.hpp"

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
