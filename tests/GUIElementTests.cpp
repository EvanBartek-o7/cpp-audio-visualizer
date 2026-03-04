#include "../GUIElement/GUIElement.hpp"
#include <cassert>
#include <iostream>

static int s_passed = 0;
static int s_failed = 0;

#define RUN_TEST(test)                                        \
    try                                                       \
    {                                                         \
        test();                                               \
        ++s_passed;                                           \
        std::cout << "[PASS] " << #test << "\n";             \
    }                                                         \
    catch (const std::exception& e)                          \
    {                                                         \
        ++s_failed;                                           \
        std::cout << "[FAIL] " << #test                      \
                  << " -- " << e.what() << "\n";             \
    }                                                         \
    catch (...)                                               \
    {                                                         \
        ++s_failed;                                           \
        std::cout << "[FAIL] " << #test << " -- assertion failed\n"; \
    }

class TestElement : public GUIElement
{
public:
    TestElement(const ivec3& color)
        : GUIElement(color)
    {
    }

    void Draw(Screen&) const override
    {
        // just wana test the abst class so do nothing
    }
};

void test_getId_returnsUniqueIncreasingIds()
{
    ivec3 c(255, 0, 0);
    TestElement a(c);
    TestElement b(c);

    assert(b.getId() == a.getId() + 1);
}

void test_getId_isNonNegative()
{
    ivec3 c(0, 255, 0);
    TestElement e(c);

    assert(e.getId() >= 0);
}

void test_getColor_returnsConstructedColor()
{
    ivec3 expected(128, 64, 32);
    TestElement e(expected);

    assert(e.getColor() == expected);
}

void test_getColor_blackColor()
{
    ivec3 black(0, 0, 0);
    TestElement e(black);

    assert(e.getColor() == black);
}

void test_getColor_whiteColor()
{
    ivec3 white(255, 255, 255);
    TestElement e(white);

    assert(e.getColor() == white);
}

void test_destructor_heapAllocatedElementDestroysCleanly()
{
    ivec3 c(10, 20, 30);
    GUIElement* e = new TestElement(c);
    delete e; 
}

void test_destructor_virtualDispatchOnBasePointer()
{
    bool destroyed = false;

    struct Tracked : public GUIElement
    {
        bool& flag;
        Tracked(const ivec3& c, bool& f) : GUIElement(c), flag(f) {}
        ~Tracked() override { flag = true; }
        void Draw(Screen&) const override {}
    };

    {
        ivec3 c(1, 2, 3);
        GUIElement* e = new Tracked(c, destroyed);
        delete e;
    }

    assert(destroyed);
}

int main()
{
    RUN_TEST(test_getId_returnsUniqueIncreasingIds);
    RUN_TEST(test_getId_isNonNegative);

    RUN_TEST(test_getColor_returnsConstructedColor);
    RUN_TEST(test_getColor_blackColor);
    RUN_TEST(test_getColor_whiteColor);

    RUN_TEST(test_destructor_heapAllocatedElementDestroysCleanly);
    RUN_TEST(test_destructor_virtualDispatchOnBasePointer);

    std::cout << "\n=== Results: " << s_passed << " passed, " << s_failed << " failed ===\n";

    if (s_failed != 0)
    {
        return 1;
    }

    return 0;
}