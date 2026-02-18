//     Author    : Karma Llanos
// Date Modified : 02/17/2026

#ifndef __SCREEN_HPP__
#define __SCREEN_HPP__

#include <SDL3/SDL.h>
#include "vec2.hpp"
#include "vec3.hpp"

class Screen
{
private:
    unsigned int screenWidth, screenHeight;
    SDL_Surface* surface;

public:
    // Constructor & Destructor
    Screen(unsigned int width, unsigned int height);
    ~Screen(); 

    // Prevent Making Copies 
    Screen(const Screen&) = delete;
    Screen& operator=(const Screen&) = delete;

    // Place One Pixel on Screen
    void setPixel(const ivec2& pos, const ivec3& rgb); // for int coords

    void setPixel(const vec2& pos, const vec3& rgb); // for float coords

    // Bresenham Line (starting point to end point + color)
    void drawLine(const ivec2& start, const ivec2& end, const ivec3& rgb); // for int coords

    void drawLine(const vec2& start, const vec2& end, const vec3& rgb); // for float coords

    // Drawing Box (corner1, corner2, color/rgb)
    voic drawBox(const ivec2& corner1, const ivec2$ corner2, const ivec3& rgb);

    // Blitting Process
    void blitTo(SDL_Surface* destination) const;

    // Getters for Read-Only Checks (unit testing)
    /// Check Resolution of Screen
    unsigned int getWidth() const { return screenWidth; }
    unsigned int getHeight() const { return screenHeight; }
    /// Check Surface
    bool isValid() const { return sdlSurface != nullptr; }
}

#endif