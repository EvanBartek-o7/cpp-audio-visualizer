#ifndef FFTANALYZER_HPP
#define FFTANALYZER_HPP

#include <vector>
#include <complex>
#include <cmath>
#include <algorithm>

namespace FFTAnalyzer {

static void fft(std::vector<std::complex<float>>& x)
{
    int n = static_cast<int>(x.size());
    if (n <= 1) return;

    // bit-reversal permutation
    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) std::swap(x[i], x[j]);
    }

    // Cooley-Tukey iterative FFT
    for (int len = 2; len <= n; len <<= 1) {
        float angle = -2.0f * static_cast<float>(M_PI) / len;
        std::complex<float> wlen(std::cos(angle), std::sin(angle));
        for (int i = 0; i < n; i += len) {
            std::complex<float> w(1.0f, 0.0f);
            for (int j = 0; j < len / 2; ++j) {
                std::complex<float> u = x[i + j];
                std::complex<float> v = x[i + j + len / 2] * w;
                x[i + j]             = u + v;
                x[i + j + len / 2]   = u - v;
                w *= wlen;
            }
        }
    }
}

// Compute numBars log-spaced frequency magnitudes from a window of PCM samples.
// samples     - full decoded F32 mono buffer
// centerSample - current playback position (sample index)
// fftSize     - must be power of 2 (e.g. 2048)
// numBars     - number of output frequency bands
// sampleRate  - e.g. 44100
// Returns normalized [0,1] magnitudes, bass on left, treble on right.
static std::vector<float> compute(const std::vector<float>& samples,
                                  int centerSample,
                                  int fftSize,
                                  int numBars,
                                  int sampleRate)
{
    std::vector<float> result(numBars, 0.0f);
    if (samples.empty() || fftSize <= 0 || numBars <= 0) return result;

    int half = fftSize / 2;
    int start = centerSample - half;

    // static scratch buffers — allocated once, reused every frame
    static std::vector<std::complex<float>> buf;
    static std::vector<float> mag_static;
    if (static_cast<int>(buf.size()) != fftSize) {
        buf.resize(fftSize);
        mag_static.resize(fftSize / 2);
    }

    // build windowed input, zero-padding out-of-range regions
    for (int i = 0; i < fftSize; ++i) {
        int idx = start + i;
        float sample = (idx >= 0 && idx < static_cast<int>(samples.size()))
                       ? samples[idx] : 0.0f;
        // Hanning window
        float w = 0.5f * (1.0f - std::cos(2.0f * static_cast<float>(M_PI) * i / (fftSize - 1)));
        buf[i] = { sample * w, 0.0f };
    }

    fft(buf);

    // log magnitude for positive frequencies only [0, fftSize/2]
    int bins = fftSize / 2;
    std::vector<float>& mag = mag_static;
    for (int k = 0; k < bins; ++k)
        mag[k] = std::log(1.0f + std::abs(buf[k]));

    // log-spaced frequency bands: 40 Hz to 20 kHz
    const float fLow  = 40.0f;
    const float fHigh = 20000.0f;
    const float logLow  = std::log(fLow);
    const float logHigh = std::log(fHigh);

    for (int bar = 0; bar < numBars; ++bar) {
        float f0 = std::exp(logLow + (logHigh - logLow) *  bar      / numBars);
        float f1 = std::exp(logLow + (logHigh - logLow) * (bar + 1) / numBars);

        // convert Hz to FFT bin indices
        int k0 = static_cast<int>(f0 * fftSize / sampleRate);
        int k1 = static_cast<int>(f1 * fftSize / sampleRate);
        k0 = std::max(0, std::min(k0, bins - 1));
        k1 = std::max(k0, std::min(k1, bins - 1));

        float sum = 0.0f;
        int count = k1 - k0 + 1;
        for (int k = k0; k <= k1; ++k) sum += mag[k];
        result[bar] = sum / count;
    }

    // Fixed-reference normalization: preserves amplitude dynamics so silence reads
    // as near-zero bars and loud audio reads as tall bars.
    // log(1 + |X[k]|) for a full-scale 2048-pt FFT peaks around 6.9;
    // refLevel is calibrated so typical mastered music fills the display.
    // We still allow per-frame peaks to go to 1.0, but only when they exceed
    // refLevel — otherwise quiet sections stay proportionally low.
    const float refLevel = 5.5f;
    float maxVal = *std::max_element(result.begin(), result.end());
    float divisor = (maxVal > refLevel) ? maxVal : refLevel;
    for (float& v : result)
        v = std::min(1.0f, v / divisor);

    return result;
}

} // namespace FFTAnalyzer

#endif
