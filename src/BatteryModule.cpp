#include "BatteryModule.hpp"

BatteryModule::BatteryModule(std::string format,
                             std::chrono::seconds interval)
    : ScheduledModule(std::move(format), interval),
      capacity_file_("/sys/class/power_supply/BAT0/capacity"),
      status_file_("/sys/class/power_supply/BAT0/status"){
    if (!capacity_file_) {
        throw std::runtime_error("cannot open battery capacity file");
    }
    if (!status_file_) {
        throw std::runtime_error("cannot open battery status file");
    }
}

SchedulerClock::time_point BatteryModule::run() {
    std::string capacity;
    std::string status;

    capacity_file_.clear();
    capacity_file_.seekg(0);
    capacity_file_ >> capacity;

    status_file_.clear();
    status_file_.seekg(0);
    std::getline(status_file_, status);

    block_.text = status + " " + capacity + "%";

    return SchedulerClock::now() + interval_;
}
