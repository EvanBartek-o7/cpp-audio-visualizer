#include "../vec2.hpp"
#include <iostream>
#include <cmath>

int tests_passed = 0;
int tests_failed = 0;

bool floatEquals(float a, float b, float epsilon = 0.0001f) {
    return std::abs(a - b) < epsilon;
}

void reportTest(const std::string& testName, bool passed) {
    if (passed) {
        std::cout << "[PASS] " << testName << std::endl;
        tests_passed++;
    } else {
        std::cout << "[FAIL] " << testName << std::endl;
        tests_failed++;
    }
}

int main() {
    std::cout << "vec2/ivec2 test suite" << std::endl;

    // -----------------------------
    // VEC2 CONSTRUCTION
    // -----------------------------
    std::cout << "\nvec2 construction" << std::endl;
    vec2 v1;
    reportTest("vec2 default constructor", v1.x == 0.0f && v1.y == 0.0f);
    vec2 v2(3.0f, 4.0f);
    reportTest("vec2 parameterized constructor", v2.x == 3.0f && v2.y == 4.0f);
    vec2 v3(v2);
    reportTest("vec2 copy constructor", v3.x == 3.0f && v3.y == 4.0f);

    // -----------------------------
    // VEC2 ASSIGNMENT
    // -----------------------------
    std::cout << "\nvec2 assignment" << std::endl;
    vec2 v4(1.0f, 2.0f);
    vec2 v5(5.0f, 6.0f);
    v4 = v5;
    reportTest("vec2 assignment operator", v4.x == 5.0f && v4.y == 6.0f);
    v4 = v4;
    reportTest("vec2 self-assignment", v4.x == 5.0f && v4.y == 6.0f);

    // -----------------------------
    // VEC2 OPERATIONS
    // -----------------------------
    std::cout << "\nvec2 operations" << std::endl;
    vec2 v6(1.0f, 2.0f);
    vec2 v7(3.0f, 4.0f);
    vec2 sum = v6 + v7;
    reportTest("vec2 addition", sum.x == 4.0f && sum.y == 6.0f);
    vec2 diff = v7 - v6;
    reportTest("vec2 subtraction", diff.x == 2.0f && diff.y == 2.0f);
    vec2 scaled = v6 * 3.0f;
    reportTest("vec2 scalar multiplication", scaled.x == 3.0f && scaled.y == 6.0f);

    // -----------------------------
    // VEC2 DOT PRODUCT
    // -----------------------------
    std::cout << "\nvec2 dot product" << std::endl;
    vec2 v8(2.0f, 3.0f);
    vec2 v9(4.0f, 5.0f);
    float dot = v8.dot(v9);
    reportTest("vec2 dot product", floatEquals(dot, 23.0f));

    // -----------------------------
    // VEC2 MAGNITUDE
    // -----------------------------
    std::cout << "\nvec2 magnitude" << std::endl;
    vec2 v10(3.0f, 4.0f);
    reportTest("vec2 magnitude", floatEquals(v10.magnitude(), 5.0f));
    vec2 v11(0.0f, 0.0f);
    reportTest("vec2 zero magnitude", v11.magnitude() == 0.0f);

    // -----------------------------
    // VEC2 UNIT VECTOR
    // -----------------------------
    std::cout << "\nvec2 unit vector" << std::endl;
    vec2 v12(3.0f, 4.0f);
    vec2 unit = v12.unit();
    reportTest("vec2 unit vector x/y", floatEquals(unit.x, 0.6f) && floatEquals(unit.y, 0.8f));
    reportTest("vec2 unit magnitude", floatEquals(unit.magnitude(), 1.0f));
    vec2 v13(0.0f, 0.0f);
    vec2 zeroUnit = v13.unit();
    reportTest("vec2 zero unit vector", zeroUnit.x == 0.0f && zeroUnit.y == 0.0f);

    // -----------------------------
    // VEC2 ARRAY ACCESS
    // -----------------------------
    std::cout << "\nvec2 array access" << std::endl;
    vec2 v14(5.0f, 7.0f);
    reportTest("vec2 array access [0]", v14[0] == 5.0f);
    reportTest("vec2 array access [1]", v14[1] == 7.0f);
    v14[0] = 10.0f;
    reportTest("vec2 array modification", v14.x == 10.0f);
    reportTest("vec2 array out-of-bounds", v14[5] == v14[0]);

    // -----------------------------
    // VEC2 COMPOUND ASSIGNMENT
    // -----------------------------
    std::cout << "\nvec2 compound assignment" << std::endl;
    vec2 v15(1.0f, 2.0f);
    vec2 v16(3.0f, 4.0f);
    v15 += v16;
    reportTest("vec2 += operator", v15.x == 4.0f && v15.y == 6.0f);
    vec2 v17(10.0f, 8.0f);
    vec2 v18(3.0f, 2.0f);
    v17 -= v18;
    reportTest("vec2 -= operator", v17.x == 7.0f && v17.y == 6.0f);
    vec2 v19(2.0f, 3.0f);
    v19 *= 4.0f;
    reportTest("vec2 *= operator", v19.x == 8.0f && v19.y == 12.0f);

    // -----------------------------
    // IVEC2 TESTS
    // -----------------------------
    std::cout << "\nivec2 construction & operations" << std::endl;
    ivec2 iv1;
    reportTest("ivec2 default constructor", iv1.x == 0 && iv1.y == 0);
    ivec2 iv2(3, 4);
    reportTest("ivec2 parameterized constructor", iv2.x == 3 && iv2.y == 4);

    ivec2 iv3(2, 3);
    ivec2 iv4(4, 5);
    reportTest("ivec2 addition", (iv3 + iv4).x == 6 && (iv3 + iv4).y == 8);
    reportTest("ivec2 scalar multiplication", (iv3 * 3).x == 6 && (iv3 * 3).y == 9);
    reportTest("ivec2 dot product", iv3.dot(iv4) == 23);

    ivec2 iv5(3, 4);
    reportTest("ivec2 manhattan magnitude", floatEquals(iv5.magnitude(), 7.0f));
    ivec2 iv6(-3, 4);
    reportTest("ivec2 manhattan negative", floatEquals(iv6.magnitude(), 7.0f));

    ivec2 iv7(5, 3);
    reportTest("ivec2 unit vector", iv7.unit().x == 1 && iv7.unit().y == 1);
    ivec2 iv8(-3, 4);
    reportTest("ivec2 unit with negative", iv8.unit().x == -1 && iv8.unit().y == 1);
    ivec2 iv9(0,0);
    reportTest("ivec2 zero unit", iv9.unit().x == 0 && iv9.unit().y == 0);

    // -----------------------------
    // SUMMARY
    // -----------------------------
    std::cout << "\ntest summary" << std::endl;
    std::cout << "tests passed: " << tests_passed << std::endl;
    std::cout << "tests failed: " << tests_failed << std::endl;
    std::cout << "total tests: " << (tests_passed + tests_failed) << std::endl;

    if (tests_failed == 0) {
        std::cout << "\nall tests passed" << std::endl;
        std::cout << "Nice ( ¬⩊¬)" << std::endl;
    } else {
        std::cout << "\nsome tests failed" << std::endl;
    }

    return tests_failed;
}
