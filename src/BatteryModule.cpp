#include "BatteryModule.hpp"

#include <filesystem>
#include <format>

#include "color.hpp"

bool BatteryModule::has_battery() {
    const std::filesystem::path battery_dir{"/sys/class/power_supply/BAT0"};
    return std::filesystem::exists(battery_dir / "capacity") &&
           std::filesystem::exists(battery_dir / "status");
}

BatteryModule::BatteryModule(std::string format,
                             std::chrono::seconds interval)
    : PolledModule(std::move(format), interval),
      capacity_file_("/sys/class/power_supply/BAT0/capacity"),
      status_file_("/sys/class/power_supply/BAT0/status"){}

PollingClock::time_point BatteryModule::run() {
    std::string capacity;
    std::string status;

    capacity_file_.clear();
    capacity_file_.seekg(0);
    capacity_file_ >> capacity;

    status_file_.clear();
    status_file_.seekg(0);
    std::getline(status_file_, status);

    block_.full_text = std::vformat(format_, std::make_format_args(status, capacity));

    const int percentage = std::stoi(capacity);

    if (percentage >= 60) {
        block_.color = Color::good;
    } else if (percentage >= 40) {
        block_.color = Color::normal;
    } else if (percentage >= 20) {
        block_.color = Color::warning;
    } else {
        block_.color = Color::critical;
    }

    return PollingClock::now() + interval_;
}
