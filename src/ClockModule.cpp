#include "ClockModule.hpp"

#include <chrono>
#include <iomanip>
#include <sstream>

using namespace std::chrono;

ClockModule::ClockModule(std::string format)
    : ScheduledModule(std::move(format), seconds{60}) {
    if (format_.find("%S") != std::string::npos) {
        interval_ = seconds{1};
    }
}

SchedulerClock::time_point ClockModule::run() {
    const auto wall_now = system_clock::now();
    const auto steady_now = SchedulerClock::now();

    const std::time_t now_c = system_clock::to_time_t(wall_now);
    std::tm local_tm{};
    localtime_r(&now_c, &local_tm);

    std::ostringstream oss;
    oss << std::put_time(&local_tm, format_.c_str());
    block_.text = oss.str();

    const auto delay = interval_ - wall_now.time_since_epoch() % interval_;
    return steady_now + duration_cast<SchedulerClock::duration>(delay);
}
