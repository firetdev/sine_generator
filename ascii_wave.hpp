#pragma once

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

inline void ascii_wave(const std::vector<double>& samples, int width = 60, int step = 4) {
    for (std::size_t i = 0; i < samples.size(); i += static_cast<std::size_t>(step)) {
        double norm = (std::clamp(samples[i], -1.0, 1.0) + 1.0) * 0.5;
        int pos = static_cast<int>(norm * (width - 1));
        std::string line(width, ' ');
        line[pos] = '*';
        std::cout << line << '\n';
    }
}