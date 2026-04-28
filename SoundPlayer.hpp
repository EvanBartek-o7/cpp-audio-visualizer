#ifndef __SOUNDPLAYER_HPP__
#define __SOUNDPLAYER_HPP__

#include <SDL3/SDL.h>
#include <string>

class SoundPlayer
{
public:
    static SoundPlayer& getInstance();

    void play(const std::string& wavFile);
    void stop();
    void shutdown();

private:
    SoundPlayer();
    ~SoundPlayer();
    SoundPlayer(const SoundPlayer&)            = delete;
    SoundPlayer& operator=(const SoundPlayer&) = delete;

    SDL_AudioStream* stream;
};

#endif
