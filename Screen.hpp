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
    unsigned int width, height;
    SDL_Surface* surface;

public:
    // Constructor & Destructor
    Screen(unsigned int x, unsigned int y);
    ~Screen(); 

    // Prevent Making Copies 
    Screen(const Screen&) = delete;
    Screen& operator=(const Screen&) = delete;

    // Place One Pixel on Screen
    void setPixel(const ivec2& pos, const ivec3& rgb);

    // Bresenham Line (point1 to point2 + color)
    void drawLine(const ivec2& p0, const ivec2& p1, const ivec3& rgb);

    // Should the focus be on integer or float coordinates? - Karma 2/17

    // Drawing Box (corner1, corner2, color/rgb)
    voic drawBox(const ivec2& c1, const ivec2$ c2, const ivec3& rgb);

    // Blitting Process
    void blitTo(SDL_Surface* target) const;
}

#endif