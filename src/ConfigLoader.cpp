#include "ConfigLoader.hpp"

#include <fstream>
#include <functional>
#include <map>

#include "BatteryModule.hpp"
#include "CPUModule.hpp"
#include "ClockModule.hpp"
#include "CustomModule.hpp"
#include "MemoryModule.hpp"

namespace {
using Factory = std::function<std::unique_ptr<Module>()>;

const std::map<std::string, Factory> factories{
    {"Custom", [] { return std::make_unique<CustomModule>("uname -n", std::chrono::seconds{5}); }},
    {"CPULoad", [] { return std::make_unique<CPULoadModule>("{:.2f} {:.2f} {:.2f}", std::chrono::seconds{5}); }} ,
    {"CPUFreq", [] { return std::make_unique<CPUFreqModule>("{:.2f} {}", std::chrono::seconds{5}); }},
    {"MemoryUsed", [] { return std::make_unique<MemoryUsedModule>("{:.2f} {}", false, std::chrono::seconds{5}); }},
    {"Memory", [] { return std::make_unique<MemoryModule>("{:.0f}%", std::chrono::seconds{5}); }},
    {"Battery", [] { return std::make_unique<BatteryModule>("", std::chrono::seconds{60}); }},
    {"Clock", [] { return std::make_unique<ClockModule>("%H:%M"); }},
};
}

std::vector<std::unique_ptr<Module>>
ConfigLoader::load(const std::filesystem::path& path) const {
    std::ifstream file(path);
    if (!file.is_open()) {
        throw std::runtime_error("failed to open config file: " + path.string());
    }

    std::vector<std::unique_ptr<Module>> modules;
    std::string line;

    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#')
            continue;

        if (line.front() == '[' && line.back() == ']') {
            const std::string section = line.substr(1, line.size() - 2);

            if (section == "Battery" && !BatteryModule::has_battery())
                continue;

            const auto it = factories.find(section);
            if (it == factories.end()) {
                throw std::runtime_error("unknown module section: " + section);
            }

            modules.push_back(it->second());
        }
    }

    return modules;
}
