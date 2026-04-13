#ifndef SPECTROGRAM_HPP
#define SPECTROGRAM_HPP

#include <vector>
#include <string>
#include <cstdint>

struct Spectrogram {
    int width;
    int height;
    std::vector<float> intensities;

    bool loadFromBMP(const std::string& filename);
};

#endif
