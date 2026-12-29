#pragma once

enum class Color {
    normal,
    warning,
    critical,
};

const char* color_to_hex(Color color);
