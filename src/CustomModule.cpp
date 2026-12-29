
#include "CustomModule.hpp"

CustomModule::CustomModule(std::string path,
                           std::chrono::seconds interval)
    : PolledModule("", interval),
      path_(path)
{
}

PollingClock::time_point CustomModule::run() {
    FILE* pipe = popen(path_.c_str(), "r");
    if (!pipe) {
        throw std::runtime_error("failed to open the script");
    }

    char buffer[256];
    size_t size;
    block_.full_text.clear();
    while ((size = fread(buffer, 1, sizeof(buffer), pipe)) > 0) {
        block_.full_text.append(buffer, size);
    }

    while (block_.full_text.back() == '\n')
        block_.full_text.pop_back();

    int status = pclose(pipe);
    if (status == -1)
        throw std::runtime_error("script failed");

    const auto steady_now = PollingClock::now();
    return steady_now + interval_;   
}

