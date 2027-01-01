#include "CPUFreq.hpp"
#include "ScaleUnit.hpp"

using namespace std::chrono;

CPUFreqModule::CPUFreqModule(std::string format,
                           std::chrono::seconds interval)
    : PolledModule(std::move(format), interval),
      file_("/sys/devices/system/cpu/cpu0/cpufreq/scaling_cur_freq")
{
    std::ifstream freqmax_file("/sys/devices/system/cpu/cpu0/cpufreq/scaling_max_freq");
    std::ifstream freqmin_file("/sys/devices/system/cpu/cpu0/cpufreq/scaling_min_freq");
    if (!file_ || !freqmax_file || !freqmin_file )
        throw std::runtime_error("cannot open cpu frequency file");
    freqmax_file >> max_freq_;
    freqmin_file >> min_freq_;
    if (max_freq_ == min_freq_)
        min_freq_ = 0;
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

    double percent = 100.0 * ((static_cast<double>(khz) - min_freq_) / (max_freq_ - min_freq_));
    if (percent < 75) {
        block_.color = Color::normal;
    } else if (percent < 90) {
        block_.color = Color::warning;
    } else {
        block_.color = Color::critical;
    }

    const auto steady_now = PollingClock::now();
    return steady_now + interval_;
}
