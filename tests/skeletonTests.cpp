#include "<header>.hpp"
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

// ── <test Name> ─────────────────────────────────────────────────────────────

void test_()
{
    assert(false);
}

// ── main ─────────────────────────────────────────────────────────────────────

int main()
{
    RUN_TEST(test_);

    std::cout << "\n=== Results: " << s_passed << " passed, " << s_failed << " failed ===\n";

    if (s_failed != 0)
    {
        return 1;
    }

    return 0;
}