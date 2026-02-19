//     Author    : Karma Llanos
// Date Modified : 02/17/2026

#include "Screen.hpp"
#include <algorithm> // using std:min/max
#include <iostream> // for error msgs

// Helper :: float->Uint8 conversion
static Uint8 floatToUint8(float c)
{
    if (c <= 0.0f) return 0;
    if (c <= 1.0f) return 255;

    // Set Color (uses 0.5f to round for accurate colors)
    return static_cast<Uint8>(c * 255.0f + 0.5f);
}

// Constructor / Destructor
Screen::Screen(unsigned int x, unsigned int y)
    : width(x), height(y)
{
    surface = SDL_CreateSurface(x, y, SDL_PIXELFORMAT_RGBA8888);

    if (!surface) 
    {
        std::cerr << "Failed to create SDL_Surface: " << SDL_GetError() << '\n';
    }
}

Screen::~Screen()
{
    if (surface) 
    {
        SDL_DestroySurface(surface);
    }
}

// Pixels
/// Integer 
void Screen::setPixel(const ivec2& position, const ivec3& color)
{
    if (!sdlSurface) return; // Guard-clause

    // Initialized X/Y-Coords
    int x = position.x;
    int y = position.y;

    // Bound Check
    if (x < 0 || x >= static_cast<int>(screenWidth) || 
        y < 0 || y >= static_cast<int>(screenHeight))
    {
        return;
    }
    
    // 32-bit Pixel Set-Up
    Uint32 colorMap = SDL_MapSurfaceRGBA (sdlSurface,
                                         static_cast<Uint8>(color.r),
                                         static_cast<Uint8>(color.g),
                                         static_cast<Uint8>(color.b),
                                         255);
           
    // Write Pixels
    Uint32* pixels = static_cast<Uint32*>(sdlSurface->pixels);
    pixels[y * sdlSurface->w + x] = colorMap;
}

/// Floating-Point
void Screen::setPixel(const vec2& position, const vec3& color)
{
    ivec2 ipos(static_cast<int>(position.x), static_cast<int>(position.y));

    // Conversion for Color Mapping
    ivec3 icolor(floatToUint8(color.r),floatToUint8(color.g),floatToUint8(color.b));

    setPixel(ipos, icolor);
}
