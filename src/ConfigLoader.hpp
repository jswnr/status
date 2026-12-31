#pragma once

#include <filesystem>
#include <vector>

#include "Module.hpp"

class ConfigLoader {
public:
    std::vector<std::unique_ptr<Module>>
    load(const std::filesystem::path& path) const;
};
