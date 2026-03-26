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
    TestElement() : GUIElement()
    {
    }

    void Draw(Screen& screen, const vec2& offset) const override
    {
        // just wana test the abst class so do nothing
    }
};

void test_getId_returnsUniqueIncreasingIds()
{
    TestElement a;
    TestElement b;
    assert(b.getId() == a.getId() + 1);
}

void test_getId_isNonNegative()
{
    TestElement e;
    assert(e.getId() >= 0);
}


void test_destructor_heapAllocatedElementDestroysCleanly()
{
    GUIElement* e = new TestElement();
    delete e;
}

void test_destructor_virtualDispatchOnBasePointer()
{
    bool destroyed = false;

    struct Tracked : public GUIElement
    {
        bool& flag;
        Tracked(bool& f) : GUIElement(), flag(f) {}
        ~Tracked() override { flag = true; }
        void Draw(Screen& screen, const vec2& offset) const override {}
    };

    {
        GUIElement* e = new Tracked(destroyed);
        delete e;
    }

    assert(destroyed);
}

int main()
{
    RUN_TEST(test_getId_returnsUniqueIncreasingIds);
    RUN_TEST(test_getId_isNonNegative);

    RUN_TEST(test_destructor_heapAllocatedElementDestroysCleanly);
    RUN_TEST(test_destructor_virtualDispatchOnBasePointer);

    std::cout << "\n=== Results: " << s_passed << " passed, " << s_failed << " failed ===\n";

    if (s_failed != 0)
    {
        return 1;
    }

    return 0;
}