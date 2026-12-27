#include <chrono>
#include <iostream>
#include <thread>

#include "BatteryModule.hpp"
#include "CPUModule.hpp"
#include "ClockModule.hpp"
#include "MemoryModule.hpp"
#include "PollingQueue.hpp"

constexpr auto eps = std::chrono::milliseconds{50};

int main() {
    try {
        std::vector<std::unique_ptr<PolledModule>> polled_modules;
        polled_modules.push_back(std::make_unique<CPULoadModule>("{:.2f} {:.2f} {:.2f}", std::chrono::seconds{5}));
        polled_modules.push_back(std::make_unique<CPUFreqModule>("{} MHz", std::chrono::seconds{5}));
        polled_modules.push_back(std::make_unique<MemoryModule>("", std::chrono::seconds{5}));
        polled_modules.push_back(std::make_unique<BatteryModule>("", std::chrono::seconds{60}));
        polled_modules.push_back(std::make_unique<ClockModule>("%H:%M"));

        PollingQueue polling_queue;
        for (auto& module : polled_modules) {
            polling_queue.add({PollingClock::now(), module.get()});
        }

        for (;;) {
            std::this_thread::sleep_until(polling_queue.due());
            auto now = PollingClock::now();

            while (polling_queue.due() <= now + eps) {
                auto entry = polling_queue.pop_top();

                auto due = entry.module->run();

                polling_queue.add({due, entry.module});
            }

            const char* separator = "";
            for (auto& module : polled_modules) {
                std::cout << separator << module->text();
                separator = " | ";
            }
            std::cout << std::endl;
        }
    } catch (const std::exception& e) {
        std::cerr << "error: " << e.what() << '\n';
        return EXIT_FAILURE;
    }
}
