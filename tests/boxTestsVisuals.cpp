#include <SDL3/SDL.h>
#include <iostream>

#include "../Screen.hpp"
#include "../GUIElement/Box.hpp"

int main()
{
    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        std::cerr << "SDL_Init failed: " << SDL_GetError() << '\n';
        return 1;
    }

    constexpr unsigned int WIDTH  = 400;
    constexpr unsigned int HEIGHT = 400;

    SDL_Window* window = SDL_CreateWindow("Box Test", WIDTH, HEIGHT, 0);
    if (!window)
    {
        std::cerr << "SDL_CreateWindow failed: " << SDL_GetError() << '\n';
        SDL_Quit();
        return 1;
    }

    Screen screen(WIDTH, HEIGHT);

    // Test 1: Normal box (min, max)
    Box box1(ivec2{50, 50}, ivec2{150, 150}, ivec3{255, 0, 0});      // Red box
    box1.Draw(screen, vec2(0, 0));

    // Test 2: Inverted box (max, min) - should auto-swap
    Box box2(ivec2{250, 250}, ivec2{150, 150}, ivec3{0, 255, 0});    // Green box
    box1.Draw(screen, vec2(0, 0));

    // Test 3: Mixed inversion (x inverted, y normal)
    Box box3(ivec2{300, 50}, ivec2{200, 150}, ivec3{0, 0, 255});     // Blue box
    box1.Draw(screen, vec2(0, 0));

    // Test 4: Thin box (width 1 pixel)
    Box box4(ivec2{50, 200}, ivec2{150, 201}, ivec3{255, 255, 0});   // Yellow thin box
    box4.Draw(screen, vec2(0, 0));

    // Test 5: Tall thin box (height 1 pixel)
    Box box5(ivec2{200, 250}, ivec2{201, 350}, ivec3{255, 0, 255});  // Magenta tall thin box
    box5.Draw(screen, vec2(0, 0));

    // Test 6: Box that touches the edge
    Box box6(ivec2{0, 300}, ivec2{100, 399}, ivec3{0, 255, 255});    // Cyan box at bottom-left
    box6.Draw(screen, vec2(0, 0));

    // Test 7: Single pixel box (min == max)
    Box box7(ivec2{350, 350}, ivec2{350, 350}, ivec3{128, 128, 128}); // Gray single pixel
    box7.Draw(screen, vec2(0, 0));

    // Blit the screen surface to the window
    SDL_Surface* windowSurface = SDL_GetWindowSurface(window);
    screen.blitTo(windowSurface);
    SDL_UpdateWindowSurface(window);

    // Print info about the boxes
    std::cout << "Visual Test: 7 boxes drawn\n";
    std::cout << "  Box1 (Red):     normal order (50,50) to (150,150)\n";
    std::cout << "  Box2 (Green):   inverted order - should auto-swap to (150,150) to (250,250)\n";
    std::cout << "  Box3 (Blue):    mixed inversion - should auto-swap to (200,50) to (300,150)\n";
    std::cout << "  Box4 (Yellow):  thin box - 1 pixel height\n";
    std::cout << "  Box5 (Magenta): tall thin box - 1 pixel width\n";
    std::cout << "  Box6 (Cyan):    touches bottom-left edge\n";
    std::cout << "  Box7 (Gray):    single pixel at (350,350)\n";
    std::cout << "\nClose the window to exit.\n";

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