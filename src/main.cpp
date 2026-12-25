#include <iostream>
#include <thread>

#include "ClockModule.hpp"
#include "Scheduler.hpp"

int main(void) {
    ClockModule clock;
    Scheduler scheduler;
    scheduler.schedule({SchedulerClock::now(), &clock});

    for (;;) {
        auto now = SchedulerClock::now();

        if (scheduler.top().due > now) {
            std::this_thread::sleep_until(scheduler.top().due);
            continue;
        }

        auto entry = scheduler.top();
        scheduler.pop();

        auto due = entry.module->run();

        std::cout << entry.module->text() << std::endl;

        scheduler.schedule({due, entry.module});
    }
}
