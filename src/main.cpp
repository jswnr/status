#include <chrono>
#include <iostream>
#include <thread>

#include "CPUModule.hpp"
#include "ClockModule.hpp"
#include "MemoryModule.hpp"
#include "Scheduler.hpp"

int main() {
    std::vector<std::unique_ptr<ScheduledModule>> scheduled_modules;
    scheduled_modules.push_back(std::make_unique<MemoryModule>("", std::chrono::seconds{5}));
    scheduled_modules.push_back(std::make_unique<CPULoadModule>("{:.2f} {:.2f} {:.2f}", std::chrono::seconds{5}));
    scheduled_modules.push_back(std::make_unique<CPUFreqModule>("{} MHz", std::chrono::seconds{5}));
    scheduled_modules.push_back(std::make_unique<ClockModule>("%H:%M"));

    Scheduler scheduler;
    for (auto& module : scheduled_modules) {
        scheduler.schedule({SchedulerClock::now(), module.get()});
    }

    for (;;) {
        auto now = SchedulerClock::now();

        if (scheduler.top().due > now) {
            std::this_thread::sleep_until(scheduler.top().due);
            continue;
        }

        auto entry = scheduler.top();
        scheduler.pop();

        auto due = entry.module->run();

        for (auto& module : scheduled_modules) {
            std::cout << " | ";
            std::cout << module->text();
        }
        std::cout << std::endl;

        scheduler.schedule({due, entry.module});
    }
}
