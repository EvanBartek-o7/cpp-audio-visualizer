#include "SoundPlayer.hpp"
#include <iostream>

SoundPlayer::SoundPlayer() : stream(nullptr)
{
    // Larger buffer reduces underruns on Linux (PipeWire/PulseAudio).
    // 2048 frames ≈ 46ms at 44100 Hz — enough headroom without noticeable latency.
    SDL_SetHint(SDL_HINT_AUDIO_DEVICE_SAMPLE_FRAMES, "2048");

    // nullptr spec: use the device's native format so SDL needs zero intermediate
    // conversion at playback time (one conversion: wavSpec → device, not two).
    stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr, nullptr, nullptr);
    if (!stream)
        std::cerr << "SoundPlayer: failed to open audio device: " << SDL_GetError() << std::endl;
}

SoundPlayer::~SoundPlayer()
{
    if (stream)
        SDL_DestroyAudioStream(stream);
}

SoundPlayer& SoundPlayer::getInstance()
{
    static SoundPlayer instance;
    return instance;
}

const std::vector<float>& SoundPlayer::getSamples() const
{
    return samples_;
}

int SoundPlayer::getCurrentSampleOffset() const
{
    if (totalSamples_ == 0 || startTick_ == 0) return 0;
    // SDL_GetAudioStreamAvailable only reflects SDL's ring buffer, not total remaining.
    // Time-based tracking is reliable for any file length.
    Uint64 elapsedMs = SDL_GetTicks() - startTick_;
    int offset = static_cast<int>(elapsedMs * 44100 / 1000);
    return (offset > totalSamples_) ? totalSamples_ : offset;
}

void SoundPlayer::stop()
{
    if (!stream) return;
    SDL_ClearAudioStream(stream);
    SDL_PauseAudioStreamDevice(stream);
    samples_.clear();
    totalSamples_ = 0;
    startTick_    = 0;
}

void SoundPlayer::shutdown()
{
    if (!stream) return;
    SDL_DestroyAudioStream(stream);
    stream = nullptr;
}

void SoundPlayer::play(const std::string& wavFile)
{
    if (!stream) return;

    SDL_AudioSpec wavSpec;
    Uint8*  buf = nullptr;
    Uint32  len = 0;

    if (!SDL_LoadWAV(wavFile.c_str(), &wavSpec, &buf, &len))
    {
        std::cerr << "SoundPlayer: failed to load '" << wavFile << "': " << SDL_GetError() << std::endl;
        return;
    }

    // Push the raw WAV data immediately so audio starts without delay.
    // SDL's stream handles format conversion at playback time.
    SDL_ClearAudioStream(stream);
    SDL_SetAudioStreamFormat(stream, &wavSpec, nullptr);
    SDL_PutAudioStreamData(stream, buf, static_cast<int>(len));
    SDL_ResumeAudioStreamDevice(stream);
    startTick_ = SDL_GetTicks();  // start clock as soon as audio begins

    // Convert to F32 mono for FFT analysis — happens after playback starts
    // so there is no perceptible delay before the first sound.
    SDL_AudioSpec f32spec;
    f32spec.format   = SDL_AUDIO_F32;
    f32spec.channels = 1;
    f32spec.freq     = 44100;

    samples_.clear();
    totalSamples_ = 0;
    Uint8* cvtBuf = nullptr;
    int    cvtLen = 0;
    if (SDL_ConvertAudioSamples(&wavSpec, buf, static_cast<int>(len),
                                &f32spec, &cvtBuf, &cvtLen) && cvtBuf) {
        totalSamples_ = cvtLen / static_cast<int>(sizeof(float));
        samples_.assign(reinterpret_cast<float*>(cvtBuf),
                        reinterpret_cast<float*>(cvtBuf) + totalSamples_);
        SDL_free(cvtBuf);
    }

    SDL_free(buf);
}
