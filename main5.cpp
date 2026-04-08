#include <iostream>
#include <SDL3/SDL.h>
#include "Screen.hpp"
#include "GUIFile.hpp"
#include "GUIElement/Layout.hpp"
#include "GUIElement/Triangle.hpp"

// Build:
// g++ main5.cpp GUIFile.cpp Screen.cpp GUIElement/GUIElementFactory.cpp GUIElement/Box.cpp GUIElement/Line.cpp GUIElement/Triangle.cpp GUIElement/Point.cpp GUIElement/Layout.cpp GUIElement/GUIElement.cpp -I${SDL3_ROOT}/include -L${SDL3_ROOT}/lib -lSDL3 -o demo5
// Run: ./demo5

constexpr int RESX = 960;
constexpr int RESY = 540;

int main(int argc, char** argv)
{
    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        std::cerr << "Failed to init SDL: " << SDL_GetError() << '\n';
        return -1;
    }

    SDL_Window* window = SDL_CreateWindow("Milestone 5 Demo", RESX, RESY, 0);
    if (!window)
    {
        std::cerr << "Failed to create window: " << SDL_GetError() << '\n';
        SDL_Quit();
        return -2;
    }

    GUIFile guiFile;
    guiFile.LoadFile("milestone5.xml");
    Layout* root = guiFile.getLayout();
    if (!root)
    {
        std::cerr << "Failed to load milestone5.xml\n";
        SDL_DestroyWindow(window);
        SDL_Quit();
        return -3;
    }

    Triangle* tri    = nullptr;
    Layout*   nested = nullptr;
    for (const auto& e : root->getContents())
    {
        if (!tri)    tri    = dynamic_cast<Triangle*>(e.get());
        if (!nested) nested = dynamic_cast<Layout*>(e.get());
    }

    if (!tri || !nested)
    {
        std::cerr << "milestone5.xml must contain a triangle and a nested layout\n";
        SDL_DestroyWindow(window);
        SDL_Quit();
        return -4;
    }

    Screen s(RESX, RESY);
    const ivec3 black(0, 0, 0);
    SDL_Event event;
    bool quit = false;

    while (!quit)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
                quit = true;
        }

        // Check whether the mouse cursor is inside the triangle.
        // Root layout maps to the full screen so its pixel offset is (0, 0).
        float mx, my;
        SDL_GetMouseState(&mx, &my);
        const vec2 mousePos(mx, my);
        const vec2 rootOffset(0.0f, 0.0f);

        bool insideTriangle = Triangle::isPointInTriangle(
            mousePos,
            tri->getAPos(), tri->getBPos(), tri->getCPos(),
            rootOffset
        );

        if (insideTriangle){
            std::cout << "mouse in triangle!" << std::endl;
        }
        else{
            std::cout << "mouse not in triangle!" << std::endl;
        }

        nested->setActive(insideTriangle);

        s.drawBox(ivec2(0, 0), ivec2(RESX - 1, RESY - 1), black);

        root->Draw(s, rootOffset);

        s.blitTo(SDL_GetWindowSurface(window));
        SDL_UpdateWindowSurface(window);
    }

    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
