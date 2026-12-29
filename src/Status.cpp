#include "Status.hpp"

#include <chrono>
#include <format>
#include <iostream>
#include <thread>

#include "BatteryModule.hpp"
#include "CPUModule.hpp"
#include "ClockModule.hpp"
#include "CustomModule.hpp"
#include "MemoryModule.hpp"
#include "color.hpp"

constexpr auto eps = std::chrono::milliseconds{50};

Status::Status()
    : separator_(" | ") {
    polled_modules_.push_back(std::make_unique<CustomModule>("uname -n", std::chrono::seconds{5}));
    polled_modules_.push_back(std::make_unique<CPULoadModule>("{:.2f} {:.2f} {:.2f}", std::chrono::seconds{5}));
    polled_modules_.push_back(std::make_unique<CPUFreqModule>("{:.2f} {}", std::chrono::seconds{5}));
    polled_modules_.push_back(std::make_unique<MemoryUsedModule>("{:.2f} {}", false, std::chrono::seconds{5}));
    polled_modules_.push_back(std::make_unique<MemoryModule>("{:.0f}%", std::chrono::seconds{5}));

    if (BatteryModule::has_battery()) {
        polled_modules_.push_back(std::make_unique<BatteryModule>("", std::chrono::seconds{60}));
    }
    
    polled_modules_.push_back(std::make_unique<ClockModule>("%H:%M"));

    for (auto& module : polled_modules_) {
        polling_queue_.add({PollingClock::now(), module.get()});
    }
}

void Status::print() const {
    std::string_view sep = "";

    std::cout << "[";
    for (auto& module : polled_modules_) {
        const auto& block = module->block();

        std::cout << std::format(R"({}{{"full_text":"{}","color":"{}"}})",
                                 sep, block.full_text,
                                 color_to_hex(block.color));
        sep = ",";
    }
    std::cout << "]," << std::endl;;
}

void Status::run() {
    std::cout << R"({"version":1})" << "\n[" << std::endl;

    for (;;) {
        std::this_thread::sleep_until(polling_queue_.due());
        auto now = PollingClock::now();

        while (polling_queue_.due() <= now + eps) {
            auto entry = polling_queue_.pop_top();
            auto due = entry.module->run();

            polling_queue_.add({due, entry.module});
        }

        print();

        /*
        std::string separator = "";
        for (auto& module : polled_modules_) {
            std::cout << separator << module->text();
            separator = separator_;
        }
        std::cout << std::endl;
        */
    }
}
