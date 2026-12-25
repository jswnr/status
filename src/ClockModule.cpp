#include "ClockModule.hpp"

#include <iomanip>
#include <sstream>

SchedulerClock::time_point ClockModule::run() {
    using namespace std::chrono;

    const auto wall_now = system_clock::now();
    const auto steady_now = SchedulerClock::now();

    const std::time_t now_c = system_clock::to_time_t(wall_now);
    std::tm local_tm{};
    localtime_r(&now_c, &local_tm);

    std::ostringstream oss;
    oss << std::put_time(&local_tm, "%H:%M");
    block_.text = oss.str();

    const auto current_minute = floor<minutes>(wall_now);
    const auto next_minute = current_minute + minutes{1};
    const auto delay = next_minute - wall_now;

    return steady_now + duration_cast<SchedulerClock::duration>(delay);
}
