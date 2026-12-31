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
struct ModuleSettings {
    std::string format;
    std::chrono::seconds interval{5};
    bool use_si{false};
    std::string path;
};

using Factory = std::function<std::unique_ptr<Module>(const ModuleSettings& s)>;

const std::map<std::string, Factory> factories{
    {"Custom", [](const ModuleSettings& s) {
        //return std::make_unique<CustomModule>("uname -n", std::chrono::seconds{5});
        return std::make_unique<CustomModule>(s.path, s.interval);
    }},
    {"CPULoad", [](const ModuleSettings& s) {
        //return std::make_unique<CPULoadModule>("{:.2f} {:.2f} {:.2f}", std::chrono::seconds{5}); 
        return std::make_unique<CPULoadModule>(s.format, s.interval); 
    }},
    {"CPUFreq", [](const ModuleSettings& s) {
        //return std::make_unique<CPUFreqModule>("{:.2f} {}", std::chrono::seconds{5});
        return std::make_unique<CPUFreqModule>(s.format, s.interval);
    }},
    {"MemoryUsed", [](const ModuleSettings& s) {
        //return std::make_unique<MemoryUsedModule>("{:.2f} {}", false, std::chrono::seconds{5});
        return std::make_unique<MemoryUsedModule>(s.format, s.use_si, s.interval);
    }},
    {"Memory", [](const ModuleSettings& s) {
        //return std::make_unique<MemoryModule>("{:.0f}%", std::chrono::seconds{5});
        return std::make_unique<MemoryModule>(s.format, s.interval);
    }},
    {"Battery", [](const ModuleSettings& s) {
        //return std::make_unique<BatteryModule>("{} {}%", std::chrono::seconds{60});
        return std::make_unique<BatteryModule>(s.format, s.interval);
    }},
    {"Clock", [](const ModuleSettings& s) {
        //return std::make_unique<ClockModule>("%H:%M");
        return std::make_unique<ClockModule>(s.format); }},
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
    std::ifstream file(path);
    if (!file.is_open()) {
        throw std::runtime_error("failed to open config file: " + path.string());
    }

    std::vector<std::unique_ptr<Module>> modules;
    std::string line;
    std::string section;
    ModuleSettings settings;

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
