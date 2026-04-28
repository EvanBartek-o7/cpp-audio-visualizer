#include "SoundPlayer.hpp"
#include <iostream>

SoundPlayer::SoundPlayer() : stream(nullptr)
{
    SDL_AudioSpec spec;
    spec.format   = SDL_AUDIO_F32;
    spec.channels = 1;
    spec.freq     = 44100;

    stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, nullptr, nullptr);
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

void SoundPlayer::stop()
{
    if (!stream) return;
    SDL_ClearAudioStream(stream);
    SDL_PauseAudioStreamDevice(stream);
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

    SDL_ClearAudioStream(stream);
    SDL_SetAudioStreamFormat(stream, &wavSpec, nullptr);
    SDL_PutAudioStreamData(stream, buf, static_cast<int>(len));
    SDL_free(buf);
    SDL_ResumeAudioStreamDevice(stream);
}
