#include "../GUIElement/Layout.hpp"
#include "../GUIElement/GUIElementFactory.hpp"
#include "../Screen.hpp"
#include <SDL3/SDL.h>
#include <iostream>
#include <memory>

const int SCREEN_W = 800;
const int SCREEN_H = 600;

int main()
{
    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        std::cerr << "SDL_Init failed: " << SDL_GetError() << '\n';
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow("Layout Visual Test", SCREEN_W, SCREEN_H, 0);
    if (!window)
    {
        std::cerr << "SDL_CreateWindow failed: " << SDL_GetError() << '\n';
        SDL_Quit();
        return 1;
    }

    SDL_Surface* windowSurface = SDL_GetWindowSurface(window);
    Screen screen(SCREEN_W, SCREEN_H);

    // ── Root layout — starts at (0,0) ─────────────────────────────────────
    Layout root(ivec2(0, 0), ivec2(SCREEN_W, SCREEN_H), true);

    // red box at (10,10)
    root.add(createBox({10, 10}, {110, 110}, {255, 0, 0}));

    // white line from (10,120) to (210,120)
    root.add(createLine({10, 120}, {210, 120}, {255, 255, 255}));

    // yellow triangle with apex at top
    root.add(createTriangle(
        vec2(110, 130),
        vec2(10,  230),
        vec2(210, 230),
        {255, 255, 0}
    ));

    // ── Nested layout — starts at (300,200) ──────────────────────────────
    // same primitives at same relative positions — should look identical
    // but shifted to (300,200) in screen space
    auto child = std::make_unique<Layout>(ivec2(300, 200), ivec2(600, 500), true);

    // red box at (10,10) relative to child = (310,210) screen space
    child->add(createBox({10, 10}, {110, 110}, {255, 0, 0}));

    // white line from (10,120) to (210,120) relative = (310,320) screen space
    child->add(createLine({10, 120}, {210, 120}, {255, 255, 255}));

    // yellow triangle — same relative coords, offset by child origin
    child->add(createTriangle(
        vec2(110, 130),
        vec2(10,  230),
        vec2(210, 230),
        {255, 255, 0}
    ));

    root.add(std::move(child));

    // ── Render loop ───────────────────────────────────────────────────────
    bool quit = false;
    SDL_Event event;

    while (!quit)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
            {
                quit = true;
            }
            if (event.type == SDL_EVENT_KEY_DOWN &&
                event.key.key == SDLK_ESCAPE)
            {
                quit = true;
            }
        }

        SDL_ClearSurface(windowSurface, 0, 0, 0, 255);
        root.Draw(screen, vec2(0, 0));
        screen.blitTo(windowSurface);
        SDL_UpdateWindowSurface(window);
    }

    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}