#pragma once

enum class Color {
    good,
    normal,
    warning,
    critical,
};

const char* color_to_hex(Color color);
