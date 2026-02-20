//     Author    : Karma Llanos
// Date Modified : 02/17/2026

#include "Screen.hpp"
#include <algorithm> // using std:min/max
#include <iostream> // for error msgs

// Helper :: float->Uint8 conversion
static Uint8 floatToUint8(float c)
{
    if (c <= 0.0f) return 0;
    if (c >= 1.0f) return 255;

    return static_cast<Uint8>(c * 255.0f + 0.5f);
}

static Uint8 intToUint8(int c)
{
    if (c <= 0)   return 0;
    if (c >= 255) return 255;
    return static_cast<Uint8>(c);
}


// Constructor / Destructor
Screen::Screen(unsigned int x, unsigned int y)
    : screenWidth(x), screenHeight(y)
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
void Screen::setPixel(const vec2& position, const vec3& color)
{
    if (!surface) return;

    // Connect Initialized Vals
    int x = position.x;
    int y = position.y;

    // Bound Check
    if (x < 0 || x >= static_cast<int>(screenWidth) || 
        y < 0 || y >= static_cast<int>(screenHeight))
    {
        return;
    }
    
    Uint32 colorMap = SDL_MapSurfaceRGBA (surface,
                                         floatToUint8(color.x),
                                         floatToUint8(color.y),
                                         floatToUint8(color.z),
                                         255);
                                         
    Uint32* pixels = static_cast<Uint32*>(surface->pixels);
    pixels[y * surface->w + x] = colorMap;
}

void Screen::setPixel(const ivec2& position, const ivec3& color)
{
    if (!surface) return;

    int x = position.x;
    int y = position.y;

    if (x < 0 || x >= static_cast<int>(screenWidth) ||
        y < 0 || y >= static_cast<int>(screenHeight))
        return;

    Uint32 colorMap = SDL_MapSurfaceRGBA(surface,
                                         intToUint8(color.x),
                                         intToUint8(color.y),
                                         intToUint8(color.z),
                                         255);
    Uint32* pixels = static_cast<Uint32*>(surface->pixels);
    pixels[y * surface->w + x] = colorMap;
}


void Screen::drawLine(const vec2& start, const vec2& end, const vec3& rgb)
{
    int x0 = start.x, y0 = start.y;
    int x1 = end.x,   y1 = end.y;

    int dx = std::abs(x1 - x0);
    int sx = x0 < x1 ? 1 : -1;
    int dy = -std::abs(y1 - y0);
    int sy = y0 < y1 ? 1 : -1;
    int err = dx + dy;

    while (true) 
    {
        setPixel(vec2(x0, y0), rgb);
        if (x0 == x1 && y0 == y1) break;        
        int e2 = 2 * err;
        if (e2 >= dy) 
        {
            err += dy;
            x0 += sx;
        }
        if (e2 <= dx)
        {
            err += dx;
            y0 += sy;
        }
    }
}

void Screen::drawLine(const ivec2& start, const ivec2& end, const ivec3& rgb)
{
    int x0 = start.x, y0 = start.y;
    int x1 = end.x,   y1 = end.y;

    int dx  =  std::abs(x1 - x0);
    int sx  = x0 < x1 ? 1 : -1;
    int dy  = -std::abs(y1 - y0);
    int sy  = y0 < y1 ? 1 : -1;
    int err = dx + dy;

    while (true)
    {
        setPixel(ivec2(x0, y0), rgb);
        if (x0 == x1 && y0 == y1) break;
        int e2 = 2 * err;
        if (e2 >= dy) { err += dy; x0 += sx; }
        if (e2 <= dx) { err += dx; y0 += sy; }
    }
}



void Screen::blitTo(SDL_Surface* destination) const
{
    SDL_BlitSurface(surface, nullptr, destination, nullptr);
}


void Screen::drawBox(const ivec2& minV, const ivec2& maxV, const ivec3& rgb)
{
    int minX = std::min(minV.x, maxV.x);
    int maxX = std::max(minV.x, maxV.x);
    int minY = std::min(minV.y, maxV.y);
    int maxY = std::max(minV.y, maxV.y);

    //Filling in the box
    for (int y = minY; y <= maxY; ++y)
    {
        for (int x = minX; x <= maxX; ++x)
        {
            setPixel(ivec2(x, y), rgb);
        }
    }
}
