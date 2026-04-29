#ifndef __SOUNDPLAYER_HPP__
#define __SOUNDPLAYER_HPP__

#include <SDL3/SDL.h>
#include <string>
#include <vector>
#include <atomic>

class SoundPlayer
{
public:
    static SoundPlayer& getInstance();

    void play(const std::string& wavFile);
    void stop();
    void shutdown();

    const std::vector<float>& getSamples() const;
    int getCurrentSampleOffset() const;

private:
    SoundPlayer();
    ~SoundPlayer();
    SoundPlayer(const SoundPlayer&)            = delete;
    SoundPlayer& operator=(const SoundPlayer&) = delete;

    // Called by SDL's audio thread when more data is needed.
    void onCallback(SDL_AudioStream* stream, int additionalAmount);
    static void SDLCALL audioCallback(void* userdata, SDL_AudioStream* stream,
                                      int additionalAmount, int totalAmount);

    SDL_AudioStream*       stream;
    std::vector<float>     samples_;
    int                    totalSamples_ = 0;
    std::atomic<int>       playbackOffset_{0};
    std::atomic<bool>      playing_{false};
};

#endif
