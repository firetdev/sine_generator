#pragma once

#include <vector>
#include <string>
#include <fstream>
#include <cstdint>
#include <algorithm>

inline bool write_samples_to_wav(const std::string& filename, const std::vector<double>& samples, double sample_rate = 44100.0) {
    // Convert normalized samples into expected range (max and min value of signed 16-bit integer)
    std::vector<std::int16_t> int_samples;
    int_samples.reserve(samples.size());

    for (double sample : samples) {
        double curr_sample = std::clamp(sample, -1.0, 1.0);
        std::int16_t result = (curr_sample > 0.0) ? static_cast<std::int16_t>(32767.0 * curr_sample) : static_cast<std::int16_t>(32768.0 * curr_sample);
        int_samples.push_back(result);
    }

    // Open an output file in binary mode
    std::ofstream out(filename, std::ios::binary);
    if (!out) return false;

    // Math for values of WAV/RIFF headers
    const std::uint16_t num_channels = 1;
    const std::uint16_t bits_per_sample = 16;
    const std::uint32_t sr = static_cast<std::uint32_t>(sample_rate);
    const std::uint16_t block_align = static_cast<std::uint16_t>(num_channels * (bits_per_sample / 8));
    const std::uint32_t byte_rate = sr * block_align;
    const std::uint32_t subchunk2_size = static_cast<std::uint32_t>(int_samples.size() * sizeof(std::int16_t));
    const std::uint32_t chunk_size = 36 + subchunk2_size;
    const std::uint16_t audio_format = 1;
    const std::uint32_t subchunk1_size = 16;

    // Lambdas for writing to out on little-endian systems
    // The pointer to the value (integer) to be written is cast to char*
    // because write has signature write(char*, size)
    // Char represents one byte (out of two in uint16_t or four in uint32_t), but char[1] etc
    // will point to the next slot, and the next. The size parameter tells the function when to
    // stop looking for bytes to write
    // All this is necessary because we are writing in binary mode; this also means any text must
    // be converted to its binary representation, hence uintx_t
    auto write_u16 = [&out](std::uint16_t v) {
        out.write(reinterpret_cast<const char*>(&v), sizeof(v));
    };
    auto write_u32 = [&out](std::uint32_t v) {
        out.write(reinterpret_cast<const char*>(&v), sizeof(v));
    };

    // Write boilerplate WAV/RIFF headers
    out.write("RIFF", 4);
    write_u32(chunk_size);
    out.write("WAVE", 4);

    out.write("fmt ", 4);
    write_u32(subchunk1_size);
    write_u16(audio_format);
    write_u16(num_channels);
    write_u32(sr);
    write_u32(byte_rate);
    write_u16(block_align);
    write_u16(bits_per_sample);

    out.write("data", 4);
    write_u32(subchunk2_size);

    // Write actual samples
    if (!int_samples.empty()) {
        out.write(
            reinterpret_cast<const char*>(int_samples.data()),
            static_cast<std::streamsize>(int_samples.size() * sizeof(std::int16_t))
        );
    }

    return true;
}