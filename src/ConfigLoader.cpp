#include "ConfigLoader.hpp"

#include <fstream>
#include <functional>
#include <map>

#include "modules/Battery.hpp"
#include "modules/CPUFreq.hpp"
#include "modules/CPULoad.hpp"
#include "modules/Clock.hpp"
#include "modules/Custom.hpp"
#include "modules/Memory.hpp"

namespace {
struct ModuleSettings {
    std::optional<std::string> format;
    std::chrono::seconds interval{5};
    bool use_si{false};
    std::optional<std::string> path;
};

using Factory = std::function<std::unique_ptr<Module>(const ModuleSettings& s)>;

const std::map<std::string, Factory> factories{
    {"Custom", [](const ModuleSettings& s) {
        return std::make_unique<CustomModule>(s.path.value_or("uname -n"), s.interval);
    }},
    {"CPULoad", [](const ModuleSettings& s) {
        return std::make_unique<CPULoadModule>(s.format.value_or("{:.2f} {:.2f} {:.2f}"), s.interval);
    }},
    {"CPUFreq", [](const ModuleSettings& s) {
        return std::make_unique<CPUFreqModule>(s.format.value_or("{:.2f} {}"), s.interval);
    }},
    {"MemoryUsed", [](const ModuleSettings& s) {
        return std::make_unique<MemoryUsedModule>(s.format.value_or("{:.2f} {}"), s.use_si, s.interval);
    }},
    {"Memory", [](const ModuleSettings& s) {
        return std::make_unique<MemoryModule>(s.format.value_or("{:.0f}%"), s.interval);
    }},
    {"Battery", [](const ModuleSettings& s) {
        return std::make_unique<BatteryModule>(s.format.value_or("{} {}%"), s.interval);
    }},
    {"Clock", [](const ModuleSettings& s) {
        return std::make_unique<ClockModule>(s.format.value_or("%H:%M")); }},
    };

    std::string_view trim(std::string_view sv) {
        const auto first = sv.find_first_not_of(" \t\r\n");
        if (first == std::string_view::npos) return {};
        const auto last = sv.find_last_not_of(" \t\r\n");
        return sv.substr(first, last - first + 1);
    }
}

std::vector<std::unique_ptr<Module>>
ConfigLoader::load(const std::filesystem::path& path) const {
    std::vector<std::unique_ptr<Module>> modules;
    ModuleSettings settings;

    std::ifstream file(path);
    if (!file.is_open()) {
        for (const auto& [name, factory] : factories) {
            modules.push_back(factory(settings));
        }

        return modules;
    }

    std::string line;
    std::string section;

    auto add_last_module = [&section, &modules, &settings]() {
        const auto it = factories.find(section);
        if (it == factories.end()) {
            throw std::runtime_error("unknown module section: " + section);
        }
        
        if (section != "Battery" || BatteryModule::has_battery()) {
            modules.push_back(it->second(settings));
        }

        settings = {};
    };

    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') {
            continue;
        }

        line = trim(line);

        if (line.front() == '[' && line.back() == ']') {
            if (!section.empty()) {
                add_last_module();
            }

            section = trim(line.substr(1, line.size() - 2));
        } else {
            const auto eq = line.find('=');
            if (eq == std::string::npos) {
                throw std::runtime_error("invalid config line: " + line);
            }

            const std::string key(trim(line.substr(0, eq)));
            const std::string value(trim(line.substr(eq + 1)));

            if (key == "format") {
                settings.format = value;
            } else if (key == "path") {
                settings.path = value;
            } else if (key == "interval") {
                settings.interval = std::chrono::seconds{std::stoi(value)};
            } else if (key == "use_si") {
                settings.use_si = (value == "true" || value == "1");
            } else {
                throw std::runtime_error("unknown setting '" + key + "' in [" + section + "]");
            }
        }
    }

    add_last_module();

    return modules;
}
