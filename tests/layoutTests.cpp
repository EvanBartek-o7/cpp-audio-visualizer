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
    Layout l(vec2(0.1f, 0.2f), vec2(0.9f, 0.8f), true);
    assert(l.getStart().x > 0.09f && l.getStart().x < 0.11f);
    assert(l.getStart().y > 0.19f && l.getStart().y < 0.21f);
    assert(l.getEnd().x   > 0.89f && l.getEnd().x   < 0.91f);
    assert(l.getEnd().y   > 0.79f && l.getEnd().y   < 0.81f);
}

void test_layout_construction_storesActiveState()
{
    Layout active(vec2(0.0f, 0.0f), vec2(1.0f, 1.0f), true);
    Layout inactive(vec2(0.0f, 0.0f), vec2(1.0f, 1.0f), false);
    assert(active.isActive()   == true);
    assert(inactive.isActive() == false);
}

void test_layout_isGUIElement()
{
    Layout l(vec2(0.0f, 0.0f), vec2(1.0f, 1.0f), true);
    GUIElement* e = &l;
    assert(e != nullptr);
    assert(e->getId() == l.getId());
}

void test_layout_hasUniqueId()
{
    Layout a(vec2(0.0f, 0.0f), vec2(1.0f, 1.0f), true);
    Layout b(vec2(0.0f, 0.0f), vec2(1.0f, 1.0f), true);
    assert(a.getId() != b.getId());
}

// ── Active state ─────────────────────────────────────────────────────────────

void test_layout_setActive_toTrue()
{
    Layout l(vec2(0.0f, 0.0f), vec2(1.0f, 1.0f), false);
    l.setActive(true);
    assert(l.isActive() == true);
}

void test_layout_setActive_toFalse()
{
    Layout l(vec2(0.0f, 0.0f), vec2(1.0f, 1.0f), true);
    l.setActive(false);
    assert(l.isActive() == false);
}

// ── getContents ───────────────────────────────────────────────────────────────

void test_layout_getContents_empty()
{
    Layout l(vec2(0.0f, 0.0f), vec2(1.0f, 1.0f), true);
    assert(l.getContents().empty());
}

void test_layout_getContents_afterAdd()
{
    Layout l(vec2(0.0f, 0.0f), vec2(1.0f, 1.0f), true);
    l.add(createBox({0, 0}, {10, 10}, {255, 0, 0}));
    l.add(createLine({0, 0}, {20, 20}, {0, 255, 0}));
    assert(l.getContents().size() == 2);
}

// ── add / Draw ───────────────────────────────────────────────────────────────

void test_layout_inactiveLayout_doesNotDraw()
{
    SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "offscreen");
    SDL_Init(SDL_INIT_VIDEO);

    Screen screen(200, 200);
    // Full-screen layout, inactive — box should not appear
    Layout l(vec2(0.0f, 0.0f), vec2(1.0f, 1.0f), false);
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
    // Full-screen layout, active — box at (50,50)-(100,100) should appear red
    Layout l(vec2(0.0f, 0.0f), vec2(1.0f, 1.0f), true);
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
    // Layout occupying the bottom-right 75% of the 200x200 screen:
    // start = 0.25 → pixel 50, end = 1.0 → pixel 200
    // Box at (0,0)-(50,50) local gets drawn at screen (50,50)-(100,100)
    Layout l(vec2(0.25f, 0.25f), vec2(1.0f, 1.0f), true);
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

    // should be black at (25, 25) — before the layout start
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

    // root occupies pixels (50,50)-(250,250) on the 300x300 screen:
    //   start = 50/300 ≈ 0.1667, end = 250/300 ≈ 0.8333
    // child occupies (50,50)-(200,200) within root's 200x200 space:
    //   start = 50/200 = 0.25, end = 200/200 = 1.0
    // child's resolved pixels: (50+50, 50+50) = (100,100) to (50+200, 50+200) = (250,250)
    // box at (0,0)-(40,40) local → drawn at screen (100,100)-(140,140)
    // pixel (120,120) should be blue

    auto child = std::make_unique<Layout>(vec2(0.25f, 0.25f), vec2(1.0f, 1.0f), true);
    child->add(createBox({0, 0}, {40, 40}, {0, 0, 255}));

    Layout root(vec2(50.0f/300.0f, 50.0f/300.0f), vec2(250.0f/300.0f, 250.0f/300.0f), true);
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
    RUN_TEST(test_layout_getContents_empty);
    RUN_TEST(test_layout_getContents_afterAdd);
    RUN_TEST(test_layout_inactiveLayout_doesNotDraw);
    RUN_TEST(test_layout_activeLayout_drawsElement);
    RUN_TEST(test_layout_offsetIsApplied);
    RUN_TEST(test_layout_nestedLayout_drawsWithAccumulatedOffset);

    std::cout << "\n=== Results: " << s_passed << " passed, " << s_failed << " failed ===\n";

    return s_failed != 0 ? 1 : 0;
}
