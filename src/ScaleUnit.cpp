#include "ScaleUnit.hpp"

#include <cmath>

std::tuple<double, int> ScaleUnit(double value, int step, int count, long size)
{
    value /= pow(step, count);
    while (value > step) {
        value /= step;
        count++;
        if (count >= size)
            break;
    }
    return {value, count};
}
