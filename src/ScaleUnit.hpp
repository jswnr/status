#pragma once

#include <tuple>
#include <vector>
#include <string>

inline const std::vector<std::string> byteScale_SI = {"kB", "MB", "GB", "TB", "PB"};
inline const std::vector<std::string> byteScale = {"kiB", "MiB", "GiB", "TiB", "PiB"};
inline const std::vector<std::string> hertzScale = {"kHz", "MHz", "GHz", "THz", "PHz"};

std::tuple<double, int> ScaleUnit(double value, int step, int count, long size);
