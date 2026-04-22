#include <iostream>
#include <cstdint>
#include <SDL3/SDL.h>
#include "Screen.hpp"
#include "Visualizer.hpp"

constexpr int RESX = 960;
constexpr int RESY = 540;
constexpr int NUM_BARS = 64;
constexpr int FPS = 30;
constexpr int FRAME_DELAY_MS = 1000 / FPS;

int main(int argc, char** argv) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::cerr << "Failed to init SDL: " << SDL_GetError() << '\n';
        return -1;
    }

    SDL_Window* window = SDL_CreateWindow("VizAudio", RESX, RESY, 0);
    if (!window) {
        std::cerr << "Failed to create window: " << SDL_GetError() << '\n';
        SDL_Quit();
        return -2;
    }

    Screen screen(RESX, RESY);

    const std::string colorFile = "testSong.bmp";
    const std::string bwFile    = "testSongBW.bmp";

    Visualizer vis(RESX, RESY, NUM_BARS);

    bool loaded = vis.load(colorFile);
    if (!loaded) {
        std::cerr << "Warning: could not load " << colorFile << ", trying " << bwFile << std::endl;
        loaded = vis.load(bwFile);
    }
    if (!loaded) {
        std::cerr << "Error: neither " << colorFile << " nor " << bwFile << " found.\n";
        SDL_DestroyWindow(window);
        SDL_Quit();
        return -3;
    }

    int frame = 0;
    int totalFrames = vis.frameCount();
    Uint64 lastTick = SDL_GetTicks();
    bool quit = false;
    bool paused = false;
    SDL_Event event;

    while (!quit) {
        Uint64 now = SDL_GetTicks();

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                quit = true;
            }
            else if (event.type == SDL_EVENT_KEY_DOWN) {
                switch (event.key.key) {
                    case SDLK_ESCAPE:
                        quit = true;
                        break;
                    case SDLK_SPACE:
                        {
                            static bool useColor = true;
                            std::string newFile = useColor ? bwFile : colorFile;
                            if (vis.load(newFile)) {
                                useColor = !useColor;
                                frame = 0;
                                totalFrames = vis.frameCount();
                            } else {
                                std::cerr << "Failed to load " << newFile << std::endl;
                            }
                        }
                        break;
                    case SDLK_P:
                        paused = !paused;
                        break;
                }
            }
        }

        if (!paused && (now - lastTick >= FRAME_DELAY_MS)) {
            lastTick = now;
            vis.drawFrame(screen, frame, true);
            screen.blitTo(SDL_GetWindowSurface(window));
            SDL_UpdateWindowSurface(window);
            frame = (frame + 1) % totalFrames;
        }

        SDL_Delay(1);
    }

    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}