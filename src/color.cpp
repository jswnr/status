#include "color.hpp"

const char* color_to_hex(Color color) {
    switch (color) {
        case Color::normal:   return "#ffffff";
        case Color::warning:  return "#ffff00";
        case Color::critical: return "#ff0000";
    }
    return "#ffffff";
}
