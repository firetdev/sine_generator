#pragma once

#include <vector>
#include <cmath>
#include <numbers>

inline std::vector<double> sine_samples(double freq, int samples = 44100, double sample_rate = 44100.0) {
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

inline std::vector<double> triangle_samples(double freq, int samples = 44100, double sample_rate = 44100.0) {
    std::vector<double> result;
    result.reserve(samples);

    const double phase_step = freq / sample_rate;
    double phase = 0.0;

    for (int i = 0; i < samples; i++) {
        double value = 4.0 * std::abs(phase - 0.5) - 1.0;
        result.push_back(value);

        phase += phase_step;
        if (phase >= 1.0) {
            phase -= 1.0;
        }
    }

    return result;
}

inline std::vector<double> saw_samples(double freq, int samples = 44100, double sample_rate = 44100.0) {
    std::vector<double> result;
    result.reserve(samples);

    const double phase_step = freq / sample_rate;
    double phase = 0.0;

    for (int i = 0; i < samples; i++) {
        double value = (2.0 * phase) - 1.0;
        result.push_back(value);

        phase += phase_step;
        if (phase >= 1.0) {
            phase -= 1.0;
        }
    }

    return result;
}

inline std::vector<double> square_samples(double freq, int samples = 44100, double sample_rate = 44100.0) {
    std::vector<double> result;
    result.reserve(samples);

    const double phase_step = freq / sample_rate;
    double phase = 0.0;

    for (int i = 0; i < samples; i++) {
        double value = (phase > 0.5) ? -1.0 : 1.0;
        result.push_back(value);

        phase += phase_step;
        if (phase >= 1.0) {
            phase -= 1.0;
        }
    }

    return result;
}