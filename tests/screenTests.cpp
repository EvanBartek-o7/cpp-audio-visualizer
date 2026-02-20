// screenTests.cpp

#include "../Screen.hpp"
#include <iostream>

int main()
{
    SDL_Init(SDL_INIT_VIDEO);

    Screen s(100, 100);

    // 1. Correct dimensions
    if (s.getWidth() == 100 && s.getHeight() == 100)
        std::cout << "[PASS] Dimensions\n";
    else
        std::cout << "[FAIL] Dimensions\n";

    // 2. Surface created
    if (s.isValid())
        std::cout << "[PASS] Surface valid\n";
    else
        std::cout << "[FAIL] Surface valid\n";


    s.setPixel(vec2(50.0f, 50.0f), vec3(255.0f, 0.0f, 0.0f));
    std::cout << "[PASS] setPixel in-bounds\n";
    
    s.setPixel(vec2(-1.0f, 999.0f), vec3(255.0f, 0.0f, 0.0f));
    std::cout << "[PASS] setPixel out-of-bounds\n";

    // Float Test-Case
    s.drawLine(vec2(25.0f, 25.0f), vec2(50.0f, 50.0f), vec3(255.0f, 0.0f, 0.0f));
    std::cout << "[PASS] drawLine (float) completed\n";
   
    s.drawLine(vec2(-1.0f, 101.0f), vec2(-1.0f, 999.0f), vec3(255.0f, 0.0f, 0.0f));
    std::cout << "[PASS] drawLine (float) out-of-bounds\n";

    // Int Test-Case
    s.drawLine(ivec2(25, 25), ivec2(50, 50), ivec3(255, 0, 0));
    std::cout << "[PASS] drawLine (int) completed\n";
   
    s.drawLine(ivec2(-1, 101), ivec2(-1, 999), ivec3(255, 0, 0));
    std::cout << "[PASS] drawLine (int) out-of-bounds\n";

    // Funny Numbers
    s.drawLine(vec2(25.34f, 67.67f), ivec2(67, 25), vec3(265.0f, -1.0f, 0.0f));
    std::cout << "[PASS] drawLine (silly) completed\n";

    SDL_Quit();
    return 0;
}