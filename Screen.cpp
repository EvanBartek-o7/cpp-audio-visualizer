#include "Screen.hpp"
#include <algorithm>
#include <iostream>

float Screen::cross2D(const vec2& o, const vec2& e, const vec2& pt)
{
    return (e.x - o.x) * (pt.y - o.y) - (e.y - o.y) * (pt.x - o.x);
}

bool Screen::pointInTriangle(const vec2& p, const vec2& a, const vec2& b, const vec2& c)
{
    bool hasNeg = (cross2D(a, b, p) < 0) || (cross2D(b, c, p) < 0) || (cross2D(c, a, p) < 0);
    bool hasPos = (cross2D(a, b, p) > 0) || (cross2D(b, c, p) > 0) || (cross2D(c, a, p) > 0);
    return !(hasNeg && hasPos);
}

static Uint8 floatToUint8(float channel)
{
    constexpr float MIN_CHANNEL    = 0.0f;
    constexpr float MAX_CHANNEL    = 1.0f;
    constexpr float CHANNEL_SCALE  = 255.0f;
    constexpr float ROUNDING_OFFSET = 0.5f;

    if (channel <= MIN_CHANNEL)
    {
        return 0;
    }
    if (channel >= MAX_CHANNEL)
    {
        return 255;
    }
    return static_cast<Uint8>(channel * CHANNEL_SCALE + ROUNDING_OFFSET);
}

static Uint8 intToUint8(int channel)
{
    constexpr int MIN_CHANNEL = 0;
    constexpr int MAX_CHANNEL = 255;

    if (channel <= MIN_CHANNEL)
    {
        return 0;
    }
    if (channel >= MAX_CHANNEL)
    {
        return static_cast<Uint8>(MAX_CHANNEL);
    }
    return static_cast<Uint8>(channel);
}

Screen::Screen(unsigned int width, unsigned int height)
    : screenWidth(width), screenHeight(height)
{
    surface = SDL_CreateSurface(width, height, SDL_PIXELFORMAT_RGBA8888);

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

void Screen::setPixel(const vec2& position, const vec3& color)
{
    if (!surface)
    {
        return;
    }

    int x = position.x;
    int y = position.y;

    if (x < 0 || x >= static_cast<int>(screenWidth) ||
        y < 0 || y >= static_cast<int>(screenHeight))
    {
        return;
    }

    Uint32 colorMap = SDL_MapSurfaceRGBA(surface,
                                         floatToUint8(color.x),
                                         floatToUint8(color.y),
                                         floatToUint8(color.z),
                                         255);

    Uint32* pixels = static_cast<Uint32*>(surface->pixels);
    pixels[y * surface->w + x] = colorMap;
}

void Screen::setPixel(const ivec2& position, const ivec3& color)
{
    if (!surface)
    {
        return;
    }

    int x = position.x;
    int y = position.y;

    if (x < 0 || x >= static_cast<int>(screenWidth) ||
        y < 0 || y >= static_cast<int>(screenHeight))
    {
        return;
    }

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

    int dx  =  std::abs(x1 - x0);
    int sx  = x0 < x1 ? 1 : -1;
    int dy  = -std::abs(y1 - y0);
    int sy  = y0 < y1 ? 1 : -1;
    int err = dx + dy;

    while (true)
    {
        setPixel(vec2(x0, y0), rgb);
        if (x0 == x1 && y0 == y1)
        {
            break;
        }
        int e2 = 2 * err;
        if (e2 >= dy)
        {
            err += dy;
            x0  += sx;
        }
        if (e2 <= dx)
        {
            err += dx;
            y0  += sy;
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
        if (x0 == x1 && y0 == y1)
        {
            break;
        }
        int e2 = 2 * err;
        if (e2 >= dy)
        {
            err += dy;
            x0  += sx;
        }
        if (e2 <= dx)
        {
            err += dx;
            y0  += sy;
        }
    }
}

void Screen::drawBox(const ivec2& minV, const ivec2& maxV, const ivec3& rgb)
{
    int minX = std::min(minV.x, maxV.x);
    int maxX = std::max(minV.x, maxV.x);
    int minY = std::min(minV.y, maxV.y);
    int maxY = std::max(minV.y, maxV.y);

    for (int y = minY; y <= maxY; ++y)
    {
        for (int x = minX; x <= maxX; ++x)
        {
            setPixel(ivec2(x, y), rgb);
        }
    }
}

void Screen::blitTo(SDL_Surface* destination) const
{
    if (!destination)
    {
        std::cerr << "blitTo: destination surface is null\n";
        return;
    }
    SDL_BlitSurface(surface, nullptr, destination, nullptr);
}

void Screen::drawTriangle(const vec2& a, const vec2& b, const vec2& c, const ivec3& rgb)
{
    // Compute bounding box of the three vertices
    int minX = static_cast<int>(std::min({a.x, b.x, c.x}));
    int maxX = static_cast<int>(std::max({a.x, b.x, c.x}));
    int minY = static_cast<int>(std::min({a.y, b.y, c.y}));
    int maxY = static_cast<int>(std::max({a.y, b.y, c.y}));

    // Clamp to screen bounds
    minX = std::max(minX, 0);
    minY = std::max(minY, 0);
    maxX = std::min(maxX, static_cast<int>(screenWidth)  - 1);
    maxY = std::min(maxY, static_cast<int>(screenHeight) - 1);

    // Rasterize: draw each pixel in the bounding box that falls inside the triangle
    for (int y = minY; y <= maxY; ++y)
    {
        for (int x = minX; x <= maxX; ++x)
        {
            vec2 p(static_cast<float>(x), static_cast<float>(y));
            if (Screen::pointInTriangle(p, a, b, c))
            {
                setPixel(ivec2(x, y), rgb);
            }
        }
    }
}