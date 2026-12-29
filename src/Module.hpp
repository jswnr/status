#pragma once

#include <string>

#include "color.hpp"

struct Block {
    std::string full_text;
    Color color = Color::normal;
};

class Module {
public:
    Module(std::string format)
        :format_(format) {}
    virtual ~Module() = default;
    const Block& block() const;

protected:
    Block block_;
    std::string format_;
};
