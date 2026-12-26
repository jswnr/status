#include <chrono>
#include <iostream>
#include <thread>

#include "BatteryModule.hpp"
#include "CPUModule.hpp"
#include "ClockModule.hpp"
#include "MemoryModule.hpp"
#include "Scheduler.hpp"

int main() {
    try {
        std::vector<std::unique_ptr<ScheduledModule>> scheduled_modules;
        scheduled_modules.push_back(std::make_unique<CPULoadModule>("{:.2f} {:.2f} {:.2f}", std::chrono::seconds{5}));
        scheduled_modules.push_back(std::make_unique<CPUFreqModule>("{} MHz", std::chrono::seconds{5}));
        scheduled_modules.push_back(std::make_unique<MemoryModule>("", std::chrono::seconds{5}));
        scheduled_modules.push_back(std::make_unique<BatteryModule>("", std::chrono::seconds{60}));
        scheduled_modules.push_back(std::make_unique<ClockModule>("%H:%M"));

        Scheduler scheduler;
        for (auto& module : scheduled_modules) {
            scheduler.schedule({SchedulerClock::now(), module.get()});
        }

        for (;;) {
            std::this_thread::sleep_until(scheduler.due());

            auto entry = scheduler.pop_top();

            auto due = entry.module->run();

            const char* separator = "";
            for (auto& module : scheduled_modules) {
                std::cout << separator << module->text();
                separator = " | ";
            }
            std::cout << std::endl;

            scheduler.schedule({due, entry.module});
        }
    } catch (const std::exception& e) {
        std::cerr << "error: " << e.what() << '\n';
        return EXIT_FAILURE;
    }
}
