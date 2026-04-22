#include "../GUIElement/VisualizerElement.hpp"
#include "../Event.hpp"
#include "../EventQueue.hpp"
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

static void drainQueue()
{
    EventQueue& eq = EventQueue::getInstance();
    while (eq.hasEvents())
        delete eq.pollEvent();
}

// ── Construction ──────────────────────────────────────────────────────────────

void test_visualizerElement_construction_storesFilenames()
{
    VisualizerElement ve(960, 540, 64, "color.bmp", "bw.bmp");
    assert(ve.getColorFile() == "color.bmp");
    assert(ve.getBwFile()    == "bw.bmp");
}

void test_visualizerElement_construction_storesDimensions()
{
    VisualizerElement ve(800, 600, 32, "c.bmp", "b.bmp");
    assert(ve.getResx()    == 800);
    assert(ve.getResy()    == 600);
    assert(ve.getNumBars() == 32);
}

// ── handleEvent: LAUNCH_VISUALIZER ───────────────────────────────────────────

void test_visualizerElement_handleEvent_launchVisualizer_returnsTrue()
{
    drainQueue();
    // Files don't exist — load fails, but event is still consumed.
    VisualizerElement ve(960, 540, 64, "no_such_file.bmp", "no_such_file_bw.bmp");
    LaunchVisualizerEvent lve;
    assert(ve.handleEvent(&lve, vec2(0.0f, 0.0f)) == true);
    drainQueue();
}

// ── handleEvent: inactive element ─────────────────────────────────────────────

void test_visualizerElement_handleEvent_inactive_clickReturnsFalse()
{
    VisualizerElement ve(960, 540, 64, "no_such.bmp", "no_such_bw.bmp");
    ClickEvent ce(100.0f, 100.0f);
    assert(ve.handleEvent(&ce, vec2(0.0f, 0.0f)) == false);
}

void test_visualizerElement_handleEvent_inactive_keyReturnsFalse()
{
    VisualizerElement ve(960, 540, 64, "no_such.bmp", "no_such_bw.bmp");
    KeyEvent ke(SDLK_ESCAPE);
    assert(ve.handleEvent(&ke, vec2(0.0f, 0.0f)) == false);
}

void test_visualizerElement_handleEvent_inactive_showReturnsFalse()
{
    VisualizerElement ve(960, 540, 64, "no_such.bmp", "no_such_bw.bmp");
    ShowEvent se("main", true);
    assert(ve.handleEvent(&se, vec2(0.0f, 0.0f)) == false);
}

// ── main ─────────────────────────────────────────────────────────────────────

int main()
{
    RUN_TEST(test_visualizerElement_construction_storesFilenames);
    RUN_TEST(test_visualizerElement_construction_storesDimensions);
    RUN_TEST(test_visualizerElement_handleEvent_launchVisualizer_returnsTrue);
    RUN_TEST(test_visualizerElement_handleEvent_inactive_clickReturnsFalse);
    RUN_TEST(test_visualizerElement_handleEvent_inactive_keyReturnsFalse);
    RUN_TEST(test_visualizerElement_handleEvent_inactive_showReturnsFalse);

    std::cout << "\n=== Results: " << s_passed << " passed, " << s_failed << " failed ===\n";

    return s_failed != 0 ? 1 : 0;
}
