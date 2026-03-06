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
    GUIElement* el = createBox({0,0}, {100,100}, {255,0,0});
    assert(el != nullptr);
    delete el;
}

// ── Line ─────────────────────────────────────────────────────────────────────

void test_createLine_notNull()
{
    GUIElement* el = createLine({0,0}, {50,50}, {0,255,0});
    assert(el != nullptr);
    delete el;
}

// ── Triangle ─────────────────────────────────────────────────────────────────

void test_createTriangle_notNull()
{
    GUIElement* el = createTriangle({0,0}, {50,100}, {100,0}, {0,0,255});
    assert(el != nullptr);
    delete el;
}

// ── IDs ──────────────────────────────────────────────────────────────────────

void test_ids_areUnique()
{
    GUIElement* a = createBox({0,0}, {10,10}, {255,0,0});
    GUIElement* b = createLine({0,0}, {10,10}, {255,0,0});
    GUIElement* c = createTriangle({0,0}, {5,10}, {10,0}, {255,0,0});

    assert(a->getId() != b->getId());
    assert(b->getId() != c->getId());
    assert(a->getId() != c->getId());

    delete a;
    delete b;
    delete c;
}

// ── Color ─────────────────────────────────────────────────────────────────────

void test_color_storedCorrectly()
{
    ivec3 color = {123, 45, 67};
    GUIElement* el = createBox({0,0}, {10,10}, color);

    assert(el->getColor().x == color.x);
    assert(el->getColor().y == color.y);
    assert(el->getColor().z == color.z);

    delete el;
}

// ── main ─────────────────────────────────────────────────────────────────────

int main()
{
    RUN_TEST(test_createBox_notNull);
    RUN_TEST(test_createLine_notNull);
    RUN_TEST(test_createTriangle_notNull);
    RUN_TEST(test_ids_areUnique);
    RUN_TEST(test_color_storedCorrectly);

    std::cout << "\n=== Results: " << s_passed << " passed, " << s_failed << " failed ===\n";

    return s_failed != 0 ? 1 : 0;
}