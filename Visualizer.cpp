#include "Visualizer.hpp"
#include <algorithm>

Visualizer::Visualizer(int w, int h, int bars)
    : screenW(w), screenH(h), numBars(bars) {}

bool Visualizer::load(const std::string& filename) {
    return spectrogram.loadFromBMP(filename);
}

int Visualizer::frameCount() const {
    return spectrogram.width;
}

std::vector<float> Visualizer::getColumnIntensities(int col, bool normalize) {
    std::vector<float> intensities(numBars, 0.0f);
    if (col < 0 || col >= spectrogram.width) return intensities;

    for (int bar = 0; bar < numBars; ++bar) {
        int rowStart = spectrogram.height - (bar + 1) * spectrogram.height / numBars;
        int rowEnd   = spectrogram.height -  bar      * spectrogram.height / numBars;
        float sum = 0.0f;
        int count = 0;
        for (int row = rowStart; row < rowEnd; ++row) {
            sum += spectrogram.intensities[row * spectrogram.width + col];
            ++count;
        }
        intensities[bar] = (count > 0) ? sum / count : 0.0f;
    }

    if (normalize) {
        float minVal = *std::min_element(intensities.begin(), intensities.end());
        float maxVal = *std::max_element(intensities.begin(), intensities.end());
        float range = maxVal - minVal;
        if (range > 0.01f) {
            for (float& v : intensities)
                v = (v - minVal) / range;
        }
    }
    return intensities;
}

ivec3 Visualizer::barColor(float intensity) const {
    float t = intensity * 4.0f;
    int r = 0, g = 0, b = 0;
    if (t < 1.0f) {
        r = 0;
        g = static_cast<int>(255 * t);
        b = 255;
    } else if (t < 2.0f) {
        t -= 1.0f;
        r = 0;
        g = 255;
        b = static_cast<int>(255 * (1.0f - t));
    } else if (t < 3.0f) {
        t -= 2.0f;
        r = static_cast<int>(255 * t);
        g = 255;
        b = 0;
    } else {
        t -= 3.0f;
        r = 255;
        g = static_cast<int>(255 * (1.0f - t));
        b = 0;
    }
    return ivec3(r, g, b);
}

void Visualizer::drawBars(Screen& screen, const std::vector<float>& intensities)
{
    screen.drawBox(ivec2(0, 0), ivec2(screenW - 1, screenH - 1), ivec3(0, 0, 0));
    int barWidth = screenW / numBars;
    for (int i = 0; i < numBars; ++i) {
        int barHeight = static_cast<int>(intensities[i] * screenH);
        if (barHeight <= 0) continue;
        int x0 = i * barWidth;
        int x1 = x0 + barWidth - 2;
        int y0 = screenH - barHeight;
        int y1 = screenH - 1;
        screen.drawBox(ivec2(x0, y0), ivec2(x1, y1), barColor(intensities[i]));
    }
}

void Visualizer::drawFrame(Screen& screen, int frameIndex, bool normalize) {
    if (spectrogram.width == 0) return;
    auto intensities = getColumnIntensities(frameIndex, normalize);
    drawBars(screen, intensities);
}

void Visualizer::drawLive(Screen& screen, const std::vector<float>& intensities) {
    drawBars(screen, intensities);
}