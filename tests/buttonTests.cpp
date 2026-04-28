#include "../GUIElement/Button.hpp"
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

// ── Construction ─────────────────────────────────────────────────────────────

void test_button_construction_storesMinMaxCorner()
{
    Button b({10, 20}, {80, 60}, {255, 0, 0}, "btn", "click.wav", "menu");
    assert(b.getMinCorner().x == 10 && b.getMinCorner().y == 20);
    assert(b.getMaxCorner().x == 80 && b.getMaxCorner().y == 60);
}

void test_button_construction_storesColor()
{
    Button b({0, 0}, {50, 50}, {128, 64, 32}, "btn", "", "");
    assert(b.getColor().x == 128);
    assert(b.getColor().y == 64);
    assert(b.getColor().z == 32);
}

void test_button_construction_storesName()
{
    Button b({0, 0}, {50, 50}, {0, 0, 0}, "myButton", "", "");
    assert(b.getName() == "myButton");
}

void test_button_construction_storesSoundFile()
{
    Button b({0, 0}, {50, 50}, {0, 0, 0}, "btn", "boom.wav", "");
    assert(b.getSoundFile() == "boom.wav");
}

void test_button_construction_storesShowLayoutName()
{
    Button b({0, 0}, {50, 50}, {0, 0, 0}, "btn", "", "popupLayout");
    assert(b.getShowLayoutName() == "popupLayout");
}

void test_button_hasUniqueId()
{
    Button a({0, 0}, {50, 50}, {255, 0, 0}, "a", "", "");
    Button b({0, 0}, {50, 50}, {255, 0, 0}, "b", "", "");
    assert(a.getId() != b.getId());
}

// ── handleEvent: click hit ────────────────────────────────────────────────────

void test_button_handleEvent_clickInsideBounds_returnsTrue()
{
    drainQueue();
    Button b({10, 10}, {90, 90}, {255, 0, 0}, "btn", "s.wav", "layout");
    ClickEvent ce(50.0f, 50.0f);
    assert(b.handleEvent(&ce, vec2(0.0f, 0.0f)) == true);
    drainQueue();
}

void test_button_handleEvent_clickInsideBounds_pushesSoundEvent()
{
    drainQueue();
    Button b({10, 10}, {90, 90}, {255, 0, 0}, "btn", "click.wav", "");
    ClickEvent ce(50.0f, 50.0f);
    b.handleEvent(&ce, vec2(0.0f, 0.0f));

    EventQueue& eq = EventQueue::getInstance();
    assert(eq.hasEvents());
    Event* e = eq.pollEvent();
    assert(e->type == EventType::SOUND);
    assert(static_cast<SoundEvent*>(e)->filename == "click.wav");
    delete e;
    drainQueue();
}

void test_button_handleEvent_clickInsideBounds_pushesShowEvent()
{
    drainQueue();
    Button b({10, 10}, {90, 90}, {255, 0, 0}, "btn", "", "myLayout");
    ClickEvent ce(50.0f, 50.0f);
    b.handleEvent(&ce, vec2(0.0f, 0.0f));

    EventQueue& eq = EventQueue::getInstance();
    assert(eq.hasEvents());
    Event* e = eq.pollEvent();
    assert(e->type == EventType::SHOW);
    assert(static_cast<ShowEvent*>(e)->layoutName == "myLayout");
    assert(static_cast<ShowEvent*>(e)->visible == true);
    delete e;
    drainQueue();
}

void test_button_handleEvent_clickWithOffset_hitsCorrectly()
{
    drainQueue();
    // Button at local (10,10)-(50,50); layout offset is (100,100)
    // Absolute bounds: (110,110)-(150,150); click at (120,120) should hit
    Button b({10, 10}, {50, 50}, {255, 0, 0}, "btn", "", "");
    ClickEvent ce(120.0f, 120.0f);
    assert(b.handleEvent(&ce, vec2(100.0f, 100.0f)) == true);
    drainQueue();
}

// ── handleEvent: click miss ───────────────────────────────────────────────────

void test_button_handleEvent_clickOutsideBounds_returnsFalse()
{
    drainQueue();
    Button b({10, 10}, {90, 90}, {255, 0, 0}, "btn", "s.wav", "layout");
    ClickEvent ce(5.0f, 5.0f);
    assert(b.handleEvent(&ce, vec2(0.0f, 0.0f)) == false);
    drainQueue();
}

void test_button_handleEvent_clickOutsideBounds_pushesNoEvents()
{
    drainQueue();
    Button b({10, 10}, {90, 90}, {255, 0, 0}, "btn", "s.wav", "layout");
    ClickEvent ce(200.0f, 200.0f);
    b.handleEvent(&ce, vec2(0.0f, 0.0f));
    assert(!EventQueue::getInstance().hasEvents());
}

// ── handleEvent: non-click event ─────────────────────────────────────────────

void test_button_handleEvent_showEvent_returnsFalse()
{
    Button b({10, 10}, {90, 90}, {255, 0, 0}, "btn", "", "");
    ShowEvent se("someLayout", true);
    assert(b.handleEvent(&se, vec2(0.0f, 0.0f)) == false);
}

void test_button_handleEvent_soundEvent_returnsFalse()
{
    Button b({10, 10}, {90, 90}, {255, 0, 0}, "btn", "", "");
    SoundEvent se("file.wav");
    assert(b.handleEvent(&se, vec2(0.0f, 0.0f)) == false);
}

// ── handleEvent: empty fields ─────────────────────────────────────────────────

void test_button_handleEvent_emptySoundFile_doesNotPushSoundEvent()
{
    drainQueue();
    Button b({0, 0}, {100, 100}, {0, 0, 0}, "btn", "", "layout");
    ClickEvent ce(50.0f, 50.0f);
    b.handleEvent(&ce, vec2(0.0f, 0.0f));

    EventQueue& eq = EventQueue::getInstance();
    // only ShowEvent should be in queue, no SoundEvent
    while (eq.hasEvents())
    {
        Event* e = eq.pollEvent();
        assert(e->type != EventType::SOUND);
        delete e;
    }
}

void test_button_handleEvent_emptyShowLayout_doesNotPushShowEvent()
{
    drainQueue();
    Button b({0, 0}, {100, 100}, {0, 0, 0}, "btn", "click.wav", "");
    ClickEvent ce(50.0f, 50.0f);
    b.handleEvent(&ce, vec2(0.0f, 0.0f));

    EventQueue& eq = EventQueue::getInstance();
    while (eq.hasEvents())
    {
        Event* e = eq.pollEvent();
        assert(e->type != EventType::SHOW);
        delete e;
    }
}

// ── launchVisualizer flag ─────────────────────────────────────────────────────

void test_button_getLaunchVisualizer_defaultFalse()
{
    Button b({0, 0}, {100, 100}, {0, 0, 0}, "btn", "", "");
    assert(b.getLaunchVisualizer() == false);
}

void test_button_construction_storesLaunchVisualizerTrue()
{
    Button b({0, 0}, {100, 100}, {0, 0, 0}, "btn", "", "", true);
    assert(b.getLaunchVisualizer() == true);
}

void test_button_handleEvent_click_pushesLaunchVisualizerEvent()
{
    drainQueue();
    Button b({0, 0}, {100, 100}, {0, 0, 0}, "btn", "", "", true);
    ClickEvent ce(50.0f, 50.0f);
    b.handleEvent(&ce, vec2(0.0f, 0.0f));

    EventQueue& eq = EventQueue::getInstance();
    assert(eq.hasEvents());
    Event* e = eq.pollEvent();
    assert(e->type == EventType::LAUNCH_VISUALIZER);
    delete e;
    drainQueue();
}

void test_button_handleEvent_click_launchVisualizer_doesNotPushShowEvent()
{
    drainQueue();
    Button b({0, 0}, {100, 100}, {0, 0, 0}, "btn", "", "someLayout", true);
    ClickEvent ce(50.0f, 50.0f);
    b.handleEvent(&ce, vec2(0.0f, 0.0f));

    EventQueue& eq = EventQueue::getInstance();
    while (eq.hasEvents())
    {
        Event* e = eq.pollEvent();
        assert(e->type != EventType::SHOW);
        delete e;
    }
}

// ── openFileDialog flag ───────────────────────────────────────────────────────

void test_button_getOpenFileDialog_defaultFalse()
{
    Button b({0, 0}, {100, 100}, {0, 0, 0}, "btn", "", "");
    assert(b.getOpenFileDialog() == false);
}

void test_button_construction_storesOpenFileDialogTrue()
{
    Button b({0, 0}, {100, 100}, {0, 0, 0}, "btn", "", "", false, true);
    assert(b.getOpenFileDialog() == true);
}

void test_button_handleEvent_click_pushesOpenFileDialogEvent()
{
    drainQueue();
    Button b({0, 0}, {100, 100}, {0, 0, 0}, "btn", "", "", false, true);
    ClickEvent ce(50.0f, 50.0f);
    b.handleEvent(&ce, vec2(0.0f, 0.0f));

    EventQueue& eq = EventQueue::getInstance();
    assert(eq.hasEvents());
    Event* e = eq.pollEvent();
    assert(e->type == EventType::OPEN_FILE_DIALOG);
    delete e;
    drainQueue();
}

void test_button_handleEvent_click_openFileDialog_doesNotPushShowEvent()
{
    drainQueue();
    Button b({0, 0}, {100, 100}, {0, 0, 0}, "btn", "", "someLayout", false, true);
    ClickEvent ce(50.0f, 50.0f);
    b.handleEvent(&ce, vec2(0.0f, 0.0f));

    EventQueue& eq = EventQueue::getInstance();
    while (eq.hasEvents())
    {
        Event* e = eq.pollEvent();
        assert(e->type != EventType::SHOW);
        delete e;
    }
}

// ── main ─────────────────────────────────────────────────────────────────────

int main()
{
    RUN_TEST(test_button_construction_storesMinMaxCorner);
    RUN_TEST(test_button_construction_storesColor);
    RUN_TEST(test_button_construction_storesName);
    RUN_TEST(test_button_construction_storesSoundFile);
    RUN_TEST(test_button_construction_storesShowLayoutName);
    RUN_TEST(test_button_hasUniqueId);

    RUN_TEST(test_button_handleEvent_clickInsideBounds_returnsTrue);
    RUN_TEST(test_button_handleEvent_clickInsideBounds_pushesSoundEvent);
    RUN_TEST(test_button_handleEvent_clickInsideBounds_pushesShowEvent);
    RUN_TEST(test_button_handleEvent_clickWithOffset_hitsCorrectly);

    RUN_TEST(test_button_handleEvent_clickOutsideBounds_returnsFalse);
    RUN_TEST(test_button_handleEvent_clickOutsideBounds_pushesNoEvents);

    RUN_TEST(test_button_handleEvent_showEvent_returnsFalse);
    RUN_TEST(test_button_handleEvent_soundEvent_returnsFalse);

    RUN_TEST(test_button_handleEvent_emptySoundFile_doesNotPushSoundEvent);
    RUN_TEST(test_button_handleEvent_emptyShowLayout_doesNotPushShowEvent);

    RUN_TEST(test_button_getLaunchVisualizer_defaultFalse);
    RUN_TEST(test_button_construction_storesLaunchVisualizerTrue);
    RUN_TEST(test_button_handleEvent_click_pushesLaunchVisualizerEvent);
    RUN_TEST(test_button_handleEvent_click_launchVisualizer_doesNotPushShowEvent);

    RUN_TEST(test_button_getOpenFileDialog_defaultFalse);
    RUN_TEST(test_button_construction_storesOpenFileDialogTrue);
    RUN_TEST(test_button_handleEvent_click_pushesOpenFileDialogEvent);
    RUN_TEST(test_button_handleEvent_click_openFileDialog_doesNotPushShowEvent);

    std::cout << "\n=== Results: " << s_passed << " passed, " << s_failed << " failed ===\n";

    return s_failed != 0 ? 1 : 0;
}
