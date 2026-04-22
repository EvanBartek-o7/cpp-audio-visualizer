#include <iostream>
#include <SDL3/SDL.h>
#include "Screen.hpp"
#include "GUIFile.hpp"
#include "GUIElement/Layout.hpp"
#include "Event.hpp"
#include "EventQueue.hpp"
#include "SoundPlayer.hpp"

constexpr int RESX = 960;
constexpr int RESY = 540;

int main(int argc, char** argv)
{
    const char* xmlFile = (argc > 1) ? argv[1] : "main.xml";

    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO))
    {
        std::cerr << "Failed to init SDL: " << SDL_GetError() << '\n';
        return -1;
    }

    SDL_Window* window = SDL_CreateWindow("Milestone 6 Demo", RESX, RESY, 0);
    if (!window)
    {
        std::cerr << "Failed to create window: " << SDL_GetError() << '\n';
        SDL_Quit();
        return -2;
    }

    GUIFile guiFile;
    guiFile.LoadFile(xmlFile);
    Layout* root = guiFile.getLayout();
    if (!root)
    {
        std::cerr << "Failed to load " << xmlFile << '\n';
        SDL_DestroyWindow(window);
        SDL_Quit();
        return -3;
    }

    Screen     screen(RESX, RESY);
    EventQueue& eq = EventQueue::getInstance();
    SoundPlayer::getInstance();   // initialise audio device early

    const Rect screenRect{ {0, 0}, {RESX, RESY} };
    const ivec3 black(0, 0, 0);

    SDL_Event sdlEvent;
    bool quit = false;

    while (!quit)
    {
        // 1. Translate SDL input into custom events
        while (SDL_PollEvent(&sdlEvent))
        {
            switch (sdlEvent.type)
            {
            case SDL_EVENT_QUIT:
                quit = true;
                break;
            case SDL_EVENT_MOUSE_BUTTON_DOWN:
                eq.pushEvent(new ClickEvent(sdlEvent.button.x, sdlEvent.button.y));
                break;
            case SDL_EVENT_KEY_DOWN:
                eq.pushEvent(new KeyEvent(sdlEvent.key.key));
                break;
            }
        }

        // 2. Trickle queued events through the Layout tree
        while (eq.hasEvents())
        {
            Event* e = eq.pollEvent();
            if (e->type == EventType::SOUND)
            {
                SoundPlayer::getInstance().play(static_cast<SoundEvent*>(e)->filename);
            }
            else
            {
                root->handleEvent(e, screenRect);
            }
            delete e;
        }

        // 3. Draw
        screen.drawBox(ivec2(0, 0), ivec2(RESX - 1, RESY - 1), black);
        root->Draw(screen, vec2(0.0f, 0.0f));

        screen.blitTo(SDL_GetWindowSurface(window));
        SDL_UpdateWindowSurface(window);
        SDL_Delay(1);
    }

    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
