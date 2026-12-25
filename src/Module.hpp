#pragma once

#include <string>

enum class Color {
    normal,
    warning,
    critical,
};

struct Block {
    std::string text;
    Color color;
};

class Module {
public:
    virtual ~Module() = default;
    std::string text(void) const;

protected:
    Block block_;
};
