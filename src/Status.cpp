#include "Status.hpp"

#include <chrono>
#include <format>
#include <iostream>
#include <thread>

#include "ConfigLoader.hpp"

constexpr auto eps = std::chrono::milliseconds{50};

Status::Status()
    : separator_(" | ") {
    ConfigLoader config_loader;
    modules_ = config_loader.load("config.ini");

    for (const auto& module : modules_) {
        if (auto* polled = dynamic_cast<PolledModule*>(module.get())) {
            polled_modules_.push_back(polled);
        }
    }

    for (auto& module : polled_modules_) {
        polling_queue_.add({PollingClock::now(), module});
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
