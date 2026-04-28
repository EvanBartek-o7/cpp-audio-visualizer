#include <iostream>
#include <cstdio>
#include <cstring>
#include <string>
#include <SDL3/SDL.h>
#include "Screen.hpp"
#include "GUIFile.hpp"
#include "GUIElement/Layout.hpp"
#include "Event.hpp"
#include "EventQueue.hpp"
#include "SoundPlayer.hpp"

static std::string pipeRead(FILE* pipe)
{
    char buf[4096] = {};
    if (fgets(buf, sizeof(buf), pipe)) {
        size_t len = strlen(buf);
        while (len > 0 && (buf[len - 1] == '\n' || buf[len - 1] == '\r'))
            buf[--len] = '\0';
    }
    pclose(pipe);
    return buf;
}

static std::string runFileDialog()
{
#if defined(__APPLE__)
    FILE* pipe = popen(
        "osascript -e 'POSIX path of (choose file with prompt"
        " \"Select WAV file:\" of type {\"wav\", \"WAV\"})'", "r");
    if (!pipe) return {};
    return pipeRead(pipe);

#elif defined(__linux__)
    if (getenv("WSL_DISTRO_NAME")) {
        // \\$ escapes dollar signs so bash doesn't expand them before
        // the string reaches PowerShell.
        FILE* pipe = popen(
            "powershell.exe -NoProfile -Command \""
            "Add-Type -AssemblyName System.Windows.Forms;"
            "\\$d=New-Object System.Windows.Forms.OpenFileDialog;"
            "\\$d.Filter='WAV files (*.wav)|*.wav|All files (*.*)|*.*';"
            "if(\\$d.ShowDialog()-eq'OK'){\\$d.FileName}"
            "\"", "r");
        if (!pipe) return {};
        std::string winPath = pipeRead(pipe);
        if (winPath.empty()) return {};

        // Convert Windows path (C:\...) to a WSL path (/mnt/c/...)
        FILE* wslPipe = popen((std::string("wslpath -u \"") + winPath + "\"").c_str(), "r");
        if (!wslPipe) return winPath;
        return pipeRead(wslPipe);
    } else {
        FILE* pipe = popen(
            "zenity --file-selection --title='Select WAV file' "
            "--file-filter='WAV files (*.wav)|*.wav' 2>/dev/null || "
            "kdialog --getopenfilename . '*.wav' 2>/dev/null", "r");
        if (!pipe) return {};
        return pipeRead(pipe);
    }
#else
    return {};
#endif
}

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
    std::string selectedWavFile;

    constexpr Uint64 FRAME_MS = 33; // ~30fps for draw + blit
    Uint64 lastFrameTick = 0;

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
            else if (e->type == EventType::OPEN_FILE_DIALOG)
            {
                selectedWavFile = runFileDialog();
                if (!selectedWavFile.empty())
                    std::cout << "Selected file: " << selectedWavFile << '\n';
            }
            else if (e->type == EventType::LAUNCH_VISUALIZER)
            {
                // play() must be called BEFORE handleEvent so SoundPlayer::getSamples()
                // is populated when VisualizerElement decides whether to use live FFT mode
                if (!selectedWavFile.empty())
                    SoundPlayer::getInstance().play(selectedWavFile);
                root->handleEvent(e, screenRect);
            }
            else
            {
                root->handleEvent(e, screenRect);
            }
            delete e;
        }

        // 3. Draw — gated to FRAME_MS so we never blit a black frame between
        //    visualizer updates (which caused the apparent lag/flicker).
        Uint64 now = SDL_GetTicks();
        if (now - lastFrameTick >= FRAME_MS)
        {
            lastFrameTick = now;
            screen.drawBox(ivec2(0, 0), ivec2(RESX - 1, RESY - 1), black);
            root->Draw(screen, vec2(0.0f, 0.0f));
            screen.blitTo(SDL_GetWindowSurface(window));
            SDL_UpdateWindowSurface(window);
        }
        SDL_Delay(1);
    }

    SoundPlayer::getInstance().shutdown();
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
