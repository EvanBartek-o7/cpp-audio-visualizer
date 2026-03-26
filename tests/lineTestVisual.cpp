#include <SDL3/SDL.h>
#include <iostream>

#include "../Screen.hpp"
#include "../GUIElement/Line.hpp"

int main()
{
    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        std::cerr << "SDL_Init failed: " << SDL_GetError() << '\n';
        return 1;
    }

    constexpr unsigned int WIDTH  = 400;
    constexpr unsigned int HEIGHT = 400;

    SDL_Window* window = SDL_CreateWindow("Line Test", WIDTH, HEIGHT, 0);
    if (!window)
    {
        std::cerr << "SDL_CreateWindow failed: " << SDL_GetError() << '\n';
        SDL_Quit();
        return 1;
    }

    Screen screen(WIDTH, HEIGHT);

    Line line(ivec2{50, 50}, ivec2{350, 350}, ivec3{255, 0, 0});
    line.Draw(screen, vec2(0, 0));

    SDL_Surface* windowSurface = SDL_GetWindowSurface(window);
    screen.blitTo(windowSurface);
    SDL_UpdateWindowSurface(window);

    // Hold window open until user closes it
    SDL_Event event;
    bool running = true;
    while (running)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
            {
                running = false;
            }
        }
    }

    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}