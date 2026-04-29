#include "SoundPlayer.hpp"
#include <iostream>

// SDL calls this from its audio thread when the device needs more data.
void SDLCALL SoundPlayer::audioCallback(void* userdata, SDL_AudioStream* stream,
                                        int additionalAmount, int /*totalAmount*/)
{
    static_cast<SoundPlayer*>(userdata)->onCallback(stream, additionalAmount);
}

void SoundPlayer::onCallback(SDL_AudioStream* stream, int additionalAmount)
{
    if (!playing_.load()) return;

    int needed = additionalAmount / static_cast<int>(sizeof(float));
    int pos    = playbackOffset_.load();
    int avail  = totalSamples_ - pos;
    int give   = (needed < avail) ? needed : avail;

    if (give > 0) {
        SDL_PutAudioStreamData(stream, samples_.data() + pos,
                               give * static_cast<int>(sizeof(float)));
        playbackOffset_.store(pos + give);
    }
}

SoundPlayer::SoundPlayer() : stream(nullptr)
{
    SDL_SetHint(SDL_HINT_AUDIO_DEVICE_SAMPLE_FRAMES, "2048");

    SDL_AudioSpec spec;
    spec.format   = SDL_AUDIO_F32;
    spec.channels = 1;
    spec.freq     = 44100;

    // Pass the callback so SDL drives data delivery from its audio thread.
    // playbackOffset_ advances only when the hardware actually requests samples,
    // giving sample-accurate sync with no startup-latency guessing.
    stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK,
                                       &spec, audioCallback, this);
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
    return playbackOffset_.load();
}

void SoundPlayer::stop()
{
    playing_.store(false);           // tell callback to stop feeding first
    SDL_PauseAudioStreamDevice(stream); // wait for any in-progress callback
    SDL_ClearAudioStream(stream);
    samples_.clear();
    totalSamples_     = 0;
    playbackOffset_.store(0);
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

    // Convert to F32 mono 44100 for both playback and FFT analysis.
    SDL_AudioSpec f32spec;
    f32spec.format   = SDL_AUDIO_F32;
    f32spec.channels = 1;
    f32spec.freq     = 44100;

    Uint8* cvtBuf = nullptr;
    int    cvtLen = 0;
    bool ok = SDL_ConvertAudioSamples(&wavSpec, buf, static_cast<int>(len),
                                      &f32spec, &cvtBuf, &cvtLen);
    SDL_free(buf);

    if (!ok || !cvtBuf)
    {
        std::cerr << "SoundPlayer: audio conversion failed: " << SDL_GetError() << std::endl;
        return;
    }

    // Stop any current playback safely before touching samples_.
    playing_.store(false);
    SDL_PauseAudioStreamDevice(stream);
    SDL_ClearAudioStream(stream);

    totalSamples_ = cvtLen / static_cast<int>(sizeof(float));
    samples_.assign(reinterpret_cast<float*>(cvtBuf),
                    reinterpret_cast<float*>(cvtBuf) + totalSamples_);
    SDL_free(cvtBuf);

    SDL_SetAudioStreamFormat(stream, &f32spec, nullptr);
    playbackOffset_.store(0);
    playing_.store(true);
    SDL_ResumeAudioStreamDevice(stream);
    // Callback now drives delivery — no SDL_PutAudioStreamData here.
}
