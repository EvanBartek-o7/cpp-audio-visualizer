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
    Screen(unsigned int width, unsigned int height);
    ~Screen(); 

    // Prevent Making Copies 
    Screen(const Screen&) = delete;
    Screen& operator=(const Screen&) = delete;

    void setPixel(const vec2& position, const vec3& color); 
    void setPixel(const ivec2& position, const ivec3& color);

    // Bresenham Line (starting point to end point + color)
    void drawLine(const vec2& start, const vec2& end, const vec3& rgb); 
    void drawLine(const ivec2& start, const ivec2& end, const ivec3& rgb);

    // Drawing Box (corner1, corner2, color/rgb)
    void drawBox(const ivec2& minV, const ivec2& maxV, const ivec3& rgb);

    // Drawing Triangle (three vertices + color) via rasterization
    void drawTriangle(const vec2& a, const vec2& b, const vec2& c, const ivec3& rgb);
    static float cross2D(const vec2& o, const vec2& e, const vec2& pt);
    static bool pointInTriangle(const vec2& p, const vec2& a, const vec2& b, const vec2& c);

    // Blitting Process
    void blitTo(SDL_Surface* destination) const;

    // Getters for Read-Only Checks (unit testing)
    /// Check Resolution of Screen
    unsigned int getWidth() const { return screenWidth; }
    unsigned int getHeight() const { return screenHeight; }

    bool isValid() const { return surface != nullptr; }
};

#endif
