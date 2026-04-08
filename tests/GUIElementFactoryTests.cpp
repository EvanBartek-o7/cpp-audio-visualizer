#include "../GUIElement/GUIElementFactory.hpp"
#include "../GUIElement/Box.hpp"
#include "../GUIElement/Line.hpp"
#include "../GUIElement/Triangle.hpp"
#include "../GUIElement/Point.hpp"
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

// ── Point ─────────────────────────────────────────────────────────────────────

void test_createPoint_notNull()
{
    auto el = createPoint({10, 20}, {255, 128, 0});
    assert(el != nullptr);
}

void test_createPoint_storesValues()
{
    auto el = createPoint({10, 20}, {255, 128, 64});
    const Point* p = dynamic_cast<const Point*>(el.get());
    assert(p != nullptr);
    assert(p->getPos().x   == 10);
    assert(p->getPos().y   == 20);
    assert(p->getColor().x == 255);
    assert(p->getColor().y == 128);
    assert(p->getColor().z == 64);
}

// ── Layout ───────────────────────────────────────────────────────────────────

void test_createLayout_notNull()
{
    auto el = createLayout(vec2(0.0f, 0.0f), vec2(1.0f, 1.0f), true);
    assert(el != nullptr);
}

void test_createLayout_storesActiveState()
{
    auto active   = createLayout(vec2(0.0f, 0.0f), vec2(1.0f, 1.0f), true);
    auto inactive = createLayout(vec2(0.0f, 0.0f), vec2(1.0f, 1.0f), false);
    assert(active->isActive()   == true);
    assert(inactive->isActive() == false);
}

void test_createLayout_storesStartEnd()
{
    auto l = createLayout(vec2(0.1f, 0.2f), vec2(0.8f, 0.9f), true);
    assert(l->getStart().x > 0.09f && l->getStart().x < 0.11f);
    assert(l->getStart().y > 0.19f && l->getStart().y < 0.21f);
    assert(l->getEnd().x   > 0.79f && l->getEnd().x   < 0.81f);
    assert(l->getEnd().y   > 0.89f && l->getEnd().y   < 0.91f);
}

// ── IDs ──────────────────────────────────────────────────────────────────────

void test_ids_areUnique()
{
    auto a = createBox({0,0}, {10,10}, {255,0,0});
    auto b = createLine({0,0}, {10,10}, {255,0,0});
    auto c = createTriangle({0,0}, {5,10}, {10,0}, {255,0,0});
    auto d = createPoint({5,5}, {128,128,128});

    assert(a->getId() != b->getId());
    assert(b->getId() != c->getId());
    assert(a->getId() != c->getId());
    assert(a->getId() != d->getId());
    assert(b->getId() != d->getId());
    assert(c->getId() != d->getId());
}

// ── main ─────────────────────────────────────────────────────────────────────

int main()
{
    RUN_TEST(test_createBox_notNull);
    RUN_TEST(test_createLine_notNull);
    RUN_TEST(test_createTriangle_notNull);
    RUN_TEST(test_createPoint_notNull);
    RUN_TEST(test_createPoint_storesValues);
    RUN_TEST(test_createLayout_notNull);
    RUN_TEST(test_createLayout_storesActiveState);
    RUN_TEST(test_createLayout_storesStartEnd);
    RUN_TEST(test_ids_areUnique);

    std::cout << "\n=== Results: " << s_passed << " passed, " << s_failed << " failed ===\n";

    return s_failed != 0 ? 1 : 0;
}
