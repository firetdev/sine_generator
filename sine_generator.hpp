#include <vector>
#include <cmath>
#include <numbers>

std::vector<double> sine_samples(double freq, int samples = 44100) {
    constexpr double sample_rate = 44100.0;

    std::vector<double> result;
    result.reserve(samples);

    for (int i = 0; i < samples; i++) {
        double t = static_cast<double>(i) / sample_rate;

        result.push_back(
            std::sin(2.0 * std::numbers::pi * freq * t)
        );
    }

    return result;
}