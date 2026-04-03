#include <iostream>
#include <cstdint>
#include <cmath>
#include <SDL3/SDL.h>
#include "Screen.hpp"
#include "GUIElement/Layout.hpp"
#include "GUIElement/Triangle.hpp"
#include "GUIElement/GUIElementFactory.hpp"

void clearSurface(SDL_Surface*);

constexpr int RESX = 960;
constexpr int RESY = 540;
constexpr float COLOR_CYCLE_SPEED = 2.0f;   // full cycles per second
constexpr float PI              = 3.14159265f;
constexpr float TWO_PI          = 2.0f * PI;
constexpr float PHASE_GREEN     = TWO_PI / 3.0f;         // 120 degrees offset
constexpr float PHASE_BLUE      = TWO_PI * 2.0f / 3.0f; // 240 degrees offset
constexpr int   COLOR_MAX       = 255;
constexpr float COLOR_HALF      = 0.5f;

// Triangle is added first in root, so its index is always 0
constexpr int TRIANGLE_INDEX = 0;

int main(int argc, char** argv)
{
	SDL_Window* window = nullptr;

	if (!SDL_Init(SDL_INIT_VIDEO))
	{
		std::cerr << "Failed to init SDL: " << SDL_GetError() << '\n';
		return -1;
	}

	window = SDL_CreateWindow("Hello Window", RESX, RESY, 0);

	if (!window)
	{
		std::cerr << "Failed to create a window: " << SDL_GetError() << '\n';
		return -2;
	}

	Screen s(RESX, RESY);

	const vec2 triA(RESX / 2.0f,        RESY / 4.0f);
	const vec2 triB(RESX / 4.0f,        RESY * 3.0f / 4.0f);
	const vec2 triC(RESX * 3.0f / 4.0f, RESY * 3.0f / 4.0f);

	auto root = createLayout(ivec2(0, 0), ivec2(RESX, RESY), true);

	root->add(createTriangle(triA, triB, triC, ivec3(0, 0, 0)));

	root->add(createBox(ivec2(10, 10), ivec2(120, 60), ivec3(80, 80, 80)));

	auto child = createLayout(
		ivec2(RESX / 2,      RESY / 2),
		ivec2(RESX - 10,     RESY - 10),
		false);

	child->add(createBox (ivec2(10,  10),  ivec2(80,  80),  ivec3(255, 100, 0)));
	child->add(createLine(ivec2(0,   0),   ivec2(100, 100), ivec3(255, 255, 0)));
	child->add(createBox (ivec2(100, 100), ivec2(200, 150), ivec3(0,   255, 100)));

	Layout* childPtr = child.get();
	root->add(std::move(child));

	float elapsedSeconds = 0.0f;
	Uint64 lastTick = SDL_GetTicks();

	SDL_Surface* buffer = SDL_CreateSurface(RESX, RESY, SDL_PIXELFORMAT_RGBA8888);
	SDL_Event event;
	bool end = false;
	while (!end)
	{
		Uint64 now       = SDL_GetTicks();
		float  deltaSecs = (now - lastTick) / 1000.0f;
		lastTick         = now;
		elapsedSeconds  += deltaSecs;

		while (SDL_PollEvent(&event))
		{
			switch(event.type)
			{
			case SDL_EVENT_QUIT:
				end = true;
				break;
			case SDL_EVENT_KEY_DOWN:
				std::cout << "Key pressed\n";
				break;
			case SDL_EVENT_KEY_UP:
				std::cout << "Key released\n";
				break;
			}
		}

		float phase = elapsedSeconds * COLOR_CYCLE_SPEED * TWO_PI;
		int r = static_cast<int>((std::sin(phase)               + 1.0f) * COLOR_HALF * COLOR_MAX);
		int g = static_cast<int>((std::sin(phase + PHASE_GREEN)  + 1.0f) * COLOR_HALF * COLOR_MAX);
		int b = static_cast<int>((std::sin(phase + PHASE_BLUE)   + 1.0f) * COLOR_HALF * COLOR_MAX);

		root->replaceAt(TRIANGLE_INDEX,
			createTriangle(triA, triB, triC, ivec3(r, g, b)));

		float mx, my;
		SDL_GetMouseState(&mx, &my);
		bool insideTri = Triangle::isPointInTriangle(
			vec2(mx, my), triA, triB, triC, vec2(0.0f, 0.0f));
		childPtr->setActive(insideTri);

		clearSurface(buffer);

		SDL_FillSurfaceRect(
			SDL_GetWindowSurface(window), nullptr,
			SDL_MapSurfaceRGBA(SDL_GetWindowSurface(window), 0, 0, 0, 255));

		root->Draw(s, vec2(0.0f, 0.0f));

		s.blitTo(SDL_GetWindowSurface(window));

		SDL_UpdateWindowSurface(window);
	}

	SDL_DestroySurface(buffer);
	SDL_DestroyWindow(window);
	SDL_Quit();

	return 0;
}

void clearSurface(SDL_Surface* buf)
{
	std::uint32_t* pixels = static_cast<std::uint32_t*>(buf->pixels);
	for (int i = 0; i < buf->w; ++i)
	{
		for (int j = 0; j < buf->h; ++j)
		{
			pixels[j * buf->w + i] = SDL_MapSurfaceRGBA(buf, 0xFF, 0x00, 0xFF, 0xFF);
		}
	}
}