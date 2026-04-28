#ifndef VISUALIZER_HPP
#define VISUALIZER_HPP

#include "Spectrogram.hpp"
#include "Screen.hpp"
#include <string>
#include <vector>

class Visualizer {
public:
    Visualizer(int screenW, int screenH, int numBars = 64);
    bool load(const std::string& filename);
    void drawFrame(Screen& screen, int frameIndex, bool normalizePerFrame = true);
    void drawLive(Screen& screen, const std::vector<float>& intensities);
    int frameCount() const;

private:
    Spectrogram spectrogram;
    int screenW, screenH, numBars;
    std::vector<float> getColumnIntensities(int col, bool normalize);
    ivec3 barColor(float intensity) const;
    void drawBars(Screen& screen, const std::vector<float>& intensities);
};

#endif
