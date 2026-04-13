#include "Spectrogram.hpp"
#include <SDL3/SDL.h>
#include <iostream>

static float luminance(uint8_t r, uint8_t g, uint8_t b) {
    return (0.2126f * r + 0.7152f * g + 0.0722f * b) / 255.0f;
}

bool Spectrogram::loadFromBMP(const std::string& filename) {
    SDL_Surface* surf = SDL_LoadBMP(filename.c_str());
    if (!surf) {
        std::cerr << "Failed to load BMP: " << SDL_GetError() << std::endl;
        return false;
    }

    SDL_Surface* img = SDL_ConvertSurface(surf, SDL_PIXELFORMAT_RGBA8888);
    SDL_DestroySurface(surf);
    if (!img) return false;

    width = img->w;
    height = img->h;
    intensities.resize(width * height);

    uint8_t* pixels = (uint8_t*)img->pixels;
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            int idx = (y * width + x) * 4;
            intensities[y * width + x] = luminance(pixels[idx], pixels[idx+1], pixels[idx+2]);
        }
    }

    SDL_DestroySurface(img);
    return true;
}