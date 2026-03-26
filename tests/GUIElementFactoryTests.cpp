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

// ── Box ──────────────────────────────────────────────────────────────────────

void test_createBox_notNull()
{
    auto el = createBox({0,0}, {100,100}, {255,0,0});
    assert(el != nullptr);
}

// ── Line ─────────────────────────────────────────────────────────────────────

void test_createLine_notNull()
{
    auto el = createLine({0,0}, {50,50}, {0,255,0});
    assert(el != nullptr);
}

// ── Triangle ─────────────────────────────────────────────────────────────────

void test_createTriangle_notNull()
{
    auto el = createTriangle({0,0}, {50,100}, {100,0}, {0,0,255});
    assert(el != nullptr);
}

// ── Layout ───────────────────────────────────────────────────────────────────

void test_createLayout_notNull()
{
    auto el = createLayout({0,0}, {100,100}, true);
    assert(el != nullptr);
}

void test_createLayout_storesActiveState()
{
    auto active   = createLayout({0,0}, {100,100}, true);
    auto inactive = createLayout({0,0}, {100,100}, false);
    assert(active->isActive()   == true);
    assert(inactive->isActive() == false);
}

void test_createLayout_storesStartEnd()
{
    auto l = createLayout({10,20}, {300,400}, true);
    assert(l->getStart().x == 10  && l->getStart().y == 20);
    assert(l->getEnd().x   == 300 && l->getEnd().y   == 400);
}


// ── IDs ──────────────────────────────────────────────────────────────────────

void test_ids_areUnique()
{
    auto a = createBox({0,0}, {10,10}, {255,0,0});
    auto b = createLine({0,0}, {10,10}, {255,0,0});
    auto c = createTriangle({0,0}, {5,10}, {10,0}, {255,0,0});


    assert(a->getId() != b->getId());
    assert(b->getId() != c->getId());
    assert(a->getId() != c->getId());
}

// ── main ─────────────────────────────────────────────────────────────────────

int main()
{
    RUN_TEST(test_createBox_notNull);
    RUN_TEST(test_createLine_notNull);
    RUN_TEST(test_createTriangle_notNull);
    RUN_TEST(test_createLayout_notNull);
    RUN_TEST(test_createLayout_storesActiveState);
    RUN_TEST(test_createLayout_storesStartEnd);
    RUN_TEST(test_ids_areUnique);

    std::cout << "\n=== Results: " << s_passed << " passed, " << s_failed << " failed ===\n";

    return s_failed != 0 ? 1 : 0;
}