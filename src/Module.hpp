#pragma once

#include <string>

enum class Color {
    normal,
    warning,
    critical,
};

struct Block {
    std::string full_text;
    Color color;
};

class Module {
public:
    Module(std::string format)
        :format_(format) {}
    virtual ~Module() = default;
    std::string full_text() const;

protected:
    Block block_;
    std::string format_;
};
