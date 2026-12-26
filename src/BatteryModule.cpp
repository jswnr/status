#include "BatteryModule.hpp"

BatteryModule::BatteryModule(std::string format,
                             std::chrono::seconds interval)
    : ScheduledModule(std::move(format), interval),
      capacity_file_("/sys/class/power_supply/BAT0/capacity") {
    if (!capacity_file_) {
        throw std::runtime_error("cannot open battery capacity file");
    }
}

SchedulerClock::time_point BatteryModule::run() {
    std::string capacity;

    capacity_file_.clear();
    capacity_file_.seekg(0);
    capacity_file_ >> capacity;

    block_.text = capacity + "%";

    return SchedulerClock::now() + interval_;
}
