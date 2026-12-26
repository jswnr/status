#include "ClockModule.hpp"

#include <chrono>
#include <iomanip>
#include <sstream>

using namespace std::chrono;

ClockModule::ClockModule(std::string format)
    : ScheduledModule(std::move(format), seconds{1}) {
    if (format_.back() == 'S') {
        interval_ = seconds{1};
    } else if (format_.back() == 'M') {
        interval_ = seconds{60};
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

    if (interval_ == seconds{60}) {
        const auto current_minute = floor<minutes>(wall_now);
        const auto next_minute = current_minute + interval_;
        const auto delay = next_minute - wall_now;

        return steady_now + duration_cast<SchedulerClock::duration>(delay);
    }
    
    return steady_now + interval_;
}
