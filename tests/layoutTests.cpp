#include "../GUIElement/Layout.hpp"
#include "../GUIElement/GUIElementFactory.hpp"
#include <cassert>
#include <iostream>

static int s_passed = 0;
static int s_failed = 0;

#define RUN_TEST(test)                                                \
    try                                                               \
    {                                                                 \
        test();                                                       \
        ++s_passed;                                                   \
        std::cout << "[PASS] " << #test << "\n";                     \
    }                                                                 \
    catch (const std::exception& e)                                  \
    {                                                                 \
        ++s_failed;                                                   \
        std::cout << "[FAIL] " << #test                              \
                  << " -- " << e.what() << "\n";                     \
    }                                                                 \
    catch (...)                                                       \
    {                                                                 \
        ++s_failed;                                                   \
        std::cout << "[FAIL] " << #test << " -- assertion failed\n"; \
    }

// ── Construction ─────────────────────────────────────────────────────────────

void test_layout_construction_storesStartEnd()
{
    Layout l(ivec2(10, 20), ivec2(100, 200), true);
    assert(l.getStart().x == 10 && l.getStart().y == 20);
    assert(l.getEnd().x == 100 && l.getEnd().y == 200);
}

void test_layout_construction_storesActiveState()
{
    Layout active(ivec2(0, 0), ivec2(100, 100), true);
    Layout inactive(ivec2(0, 0), ivec2(100, 100), false);
    assert(active.isActive()  == true);
    assert(inactive.isActive() == false);
}

void test_layout_isGUIElement()
{
    Layout l(ivec2(0, 0), ivec2(100, 100), true);
    GUIElement* e = &l;
    assert(e != nullptr);
    assert(e->getId() == l.getId());
}

void test_layout_hasUniqueId()
{
    Layout a(ivec2(0, 0), ivec2(100, 100), true);
    Layout b(ivec2(0, 0), ivec2(100, 100), true);
    assert(a.getId() != b.getId());
}

// ── Active state ─────────────────────────────────────────────────────────────

void test_layout_setActive_toTrue()
{
    Layout l(ivec2(0, 0), ivec2(100, 100), false);
    l.setActive(true);
    assert(l.isActive() == true);
}

void test_layout_setActive_toFalse()
{
    Layout l(ivec2(0, 0), ivec2(100, 100), true);
    l.setActive(false);
    assert(l.isActive() == false);
}

// ── add / Draw ───────────────────────────────────────────────────────────────

void test_layout_inactiveLayout_doesNotDraw()
{
    SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "offscreen");
    SDL_Init(SDL_INIT_VIDEO);

    Screen screen(200, 200);
    Layout l(ivec2(0, 0), ivec2(200, 200), false);
    l.add(createBox({50, 50}, {100, 100}, {255, 0, 0}));
    l.Draw(screen, vec2(0, 0));

    SDL_Surface* surf = SDL_CreateSurface(200, 200, SDL_PIXELFORMAT_RGBA8888);
    screen.blitTo(surf);
    Uint32* pixels = static_cast<Uint32*>(surf->pixels);
    Uint32  pixel  = pixels[75 * surf->w + 75];
    Uint8 r, g, b, a;
    SDL_GetRGBA(pixel, SDL_GetPixelFormatDetails(surf->format), nullptr, &r, &g, &b, &a);

    assert(r == 0 && g == 0 && b == 0);

    SDL_DestroySurface(surf);
    SDL_Quit();
}

void test_layout_activeLayout_drawsElement()
{
    SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "offscreen");
    SDL_Init(SDL_INIT_VIDEO);

    Screen screen(200, 200);
    Layout l(ivec2(0, 0), ivec2(200, 200), true);
    l.add(createBox({50, 50}, {100, 100}, {255, 0, 0}));
    l.Draw(screen, vec2(0, 0));

    SDL_Surface* surf = SDL_CreateSurface(200, 200, SDL_PIXELFORMAT_RGBA8888);
    screen.blitTo(surf);
    Uint32* pixels = static_cast<Uint32*>(surf->pixels);
    Uint32  pixel  = pixels[75 * surf->w + 75];
    Uint8 r, g, b, a;
    SDL_GetRGBA(pixel, SDL_GetPixelFormatDetails(surf->format), nullptr, &r, &g, &b, &a);

    assert(r == 255 && g == 0 && b == 0);

    SDL_DestroySurface(surf);
    SDL_Quit();
}

void test_layout_offsetIsApplied()
{
    SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "offscreen");
    SDL_Init(SDL_INIT_VIDEO);

    Screen screen(200, 200);
    // box at (0,0)->(50,50) inside a layout starting at (50,50)
    // should draw at (50,50)->(100,100) in screen space
    Layout l(ivec2(50, 50), ivec2(200, 200), true);
    l.add(createBox({0, 0}, {50, 50}, {0, 255, 0}));
    l.Draw(screen, vec2(0, 0));

    SDL_Surface* surf = SDL_CreateSurface(200, 200, SDL_PIXELFORMAT_RGBA8888);
    screen.blitTo(surf);
    Uint32* pixels = static_cast<Uint32*>(surf->pixels);

    // should be green at (75, 75) — inside the offset box
    Uint32 inside = pixels[75 * surf->w + 75];
    Uint8 r, g, b, a;
    SDL_GetRGBA(inside, SDL_GetPixelFormatDetails(surf->format), nullptr, &r, &g, &b, &a);
    assert(g == 255 && r == 0 && b == 0);

    // should be empty at (25, 25) — before the offset
    Uint32 outside = pixels[25 * surf->w + 25];
    SDL_GetRGBA(outside, SDL_GetPixelFormatDetails(surf->format), nullptr, &r, &g, &b, &a);
    assert(r == 0 && g == 0 && b == 0);

    SDL_DestroySurface(surf);
    SDL_Quit();
}

void test_layout_nestedLayout_drawsWithAccumulatedOffset()
{
    SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "offscreen");
    SDL_Init(SDL_INIT_VIDEO);

    Screen screen(300, 300);

    // root at (50,50), child at (50,50) relative to root = (100,100) screen space
    // box at (0,0)->(40,40) relative to child = (100,100)->(140,140) screen space
    auto child = std::make_unique<Layout>(ivec2(50, 50), ivec2(200, 200), true);
    child->add(createBox({0, 0}, {40, 40}, {0, 0, 255}));

    Layout root(ivec2(50, 50), ivec2(250, 250), true);
    root.add(std::move(child));
    root.Draw(screen, vec2(0, 0));

    SDL_Surface* surf = SDL_CreateSurface(300, 300, SDL_PIXELFORMAT_RGBA8888);
    screen.blitTo(surf);
    Uint32* pixels = static_cast<Uint32*>(surf->pixels);

    Uint32 pixel = pixels[120 * surf->w + 120];
    Uint8 r, g, b, a;
    SDL_GetRGBA(pixel, SDL_GetPixelFormatDetails(surf->format), nullptr, &r, &g, &b, &a);
    assert(b == 255 && r == 0 && g == 0);

    SDL_DestroySurface(surf);
    SDL_Quit();
}

// ── main ─────────────────────────────────────────────────────────────────────

int main()
{
    RUN_TEST(test_layout_construction_storesStartEnd);
    RUN_TEST(test_layout_construction_storesActiveState);
    RUN_TEST(test_layout_isGUIElement);
    RUN_TEST(test_layout_hasUniqueId);
    RUN_TEST(test_layout_setActive_toTrue);
    RUN_TEST(test_layout_setActive_toFalse);
    RUN_TEST(test_layout_inactiveLayout_doesNotDraw);
    RUN_TEST(test_layout_activeLayout_drawsElement);
    RUN_TEST(test_layout_offsetIsApplied);
    RUN_TEST(test_layout_nestedLayout_drawsWithAccumulatedOffset);

    std::cout << "\n=== Results: " << s_passed << " passed, " << s_failed << " failed ===\n";

    return s_failed != 0 ? 1 : 0;
}