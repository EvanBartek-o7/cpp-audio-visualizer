#include "../vec3.hpp"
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
    std::cout << "vec3 test suite" << std::endl;
    
    // VEC3 CONSTRUCTION
    std::cout << "\nvec3 construction" << std::endl;
    vec3 v1;
    reportTest("vec3 default constructor", v1.x == 0.0f && v1.y == 0.0f && v1.z == 0.0f);
    vec3 v2(1.0f, 2.0f, 3.0f);
    reportTest("vec3 parameterized constructor", v2.x == 1.0f && v2.y == 2.0f && v2.z == 3.0f);
    vec3 v3(v2);
    reportTest("vec3 copy constructor", v3.x == 1.0f && v3.y == 2.0f && v3.z == 3.0f);
    
    // VEC3 ASSIGNMENT
    std::cout << "\nvec3 assignment" << std::endl;
    vec3 v4(1.0f, 2.0f, 3.0f);
    vec3 v5(4.0f, 5.0f, 6.0f);
    v4 = v5;
    reportTest("vec3 assignment operator", v4.x == 4.0f && v4.y == 5.0f && v4.z == 6.0f);
    v4 = v4;
    reportTest("vec3 self-assignment", v4.x == 4.0f && v4.y == 5.0f && v4.z == 6.0f);
    
    // VEC3 CROSS PRODUCT
    std::cout << "\nvec3 cross product" << std::endl;
    vec3 v6(1.0f, 0.0f, 0.0f);
    vec3 v7(0.0f, 1.0f, 0.0f);
    vec3 cross1 = v6.cross(v7);
    reportTest("vec3 cross product i x j = k", floatEquals(cross1.x, 0.0f) && floatEquals(cross1.y, 0.0f) && floatEquals(cross1.z, 1.0f));
    
    vec3 v8(0.0f, 1.0f, 0.0f);
    vec3 v9(0.0f, 0.0f, 1.0f);
    vec3 cross2 = v8.cross(v9);
    reportTest("vec3 cross product j x k = i", floatEquals(cross2.x, 1.0f) && floatEquals(cross2.y, 0.0f) && floatEquals(cross2.z, 0.0f));
    
    vec3 v10(0.0f, 0.0f, 1.0f);
    vec3 v11(1.0f, 0.0f, 0.0f);
    vec3 cross3 = v10.cross(v11);
    reportTest("vec3 cross product k x i = j", floatEquals(cross3.x, 0.0f) && floatEquals(cross3.y, 1.0f) && floatEquals(cross3.z, 0.0f));
    
    vec3 v12(2.0f, 3.0f, 4.0f);
    vec3 v13(5.0f, 6.0f, 7.0f);
    vec3 cross4 = v12.cross(v13);
    reportTest("vec3 cross product general case", floatEquals(cross4.x, -3.0f) && floatEquals(cross4.y, 6.0f) && floatEquals(cross4.z, -3.0f));
    
    vec3 v14(1.0f, 2.0f, 3.0f);
    vec3 cross5 = v14.cross(v14);
    reportTest("vec3 cross product parallel vectors", floatEquals(cross5.x, 0.0f) && floatEquals(cross5.y, 0.0f) && floatEquals(cross5.z, 0.0f));
    
    vec3 v15(1.0f, 0.0f, 0.0f);
    vec3 v16(-1.0f, 0.0f, 0.0f);
    vec3 cross6 = v15.cross(v16);
    reportTest("vec3 cross product antiparallel vectors", floatEquals(cross6.x, 0.0f) && floatEquals(cross6.y, 0.0f) && floatEquals(cross6.z, 0.0f));
    
    // VEC3 MAGNITUDE
    std::cout << "\nvec3 magnitude" << std::endl;
    vec3 v17(2.0f, 3.0f, 6.0f);
    reportTest("vec3 magnitude", floatEquals(v17.magnitude(), 7.0f));
    vec3 v18(0.0f, 0.0f, 0.0f);
    reportTest("vec3 zero magnitude", v18.magnitude() == 0.0f);
    
    // VEC3 UNIT
    std::cout << "\nvec3 unit vector" << std::endl;
    vec3 v19(2.0f, 3.0f, 6.0f);
    vec3 unit1 = v19.unit();
    reportTest("vec3 unit magnitude is 1", floatEquals(unit1.magnitude(), 1.0f));
    vec3 v20(0.0f, 0.0f, 0.0f);
    vec3 zeroUnit = v20.unit();
    reportTest("vec3 zero unit vector", zeroUnit.x == 0.0f && zeroUnit.y == 0.0f && zeroUnit.z == 0.0f);
    
    // VEC3 ARRAY ACCESS
    std::cout << "\nvec3 array access" << std::endl;
    vec3 v21(5.0f, 7.0f, 9.0f);
    reportTest("vec3 array access [0]", v21[0] == 5.0f);
    reportTest("vec3 array access [1]", v21[1] == 7.0f);
    reportTest("vec3 array access [2]", v21[2] == 9.0f);
    v21[2] = 11.0f;
    reportTest("vec3 array access modification", v21.z == 11.0f);
    reportTest("vec3 array access out of bounds", v21[5] == v21[0]);
    
    // IVEC3 MAGNITUDE 
    std::cout << "\nivec3 magnitude (manhattan)" << std::endl;
    ivec3 iv1(3, 4, 5);
    reportTest("ivec3 manhattan magnitude", floatEquals(iv1.magnitude(), 12.0f));
    
    ivec3 iv2(-3, 4, -5);
    reportTest("ivec3 manhattan with negatives", floatEquals(iv2.magnitude(), 12.0f));
    
    ivec3 iv3(0, 0, 0);
    reportTest("ivec3 zero manhattan magnitude", iv3.magnitude() == 0.0f);
    
    ivec3 iv4(10, 0, 0);
    reportTest("ivec3 manhattan single axis", floatEquals(iv4.magnitude(), 10.0f));
    
    // IVEC3 UNIT 
    std::cout << "\nivec3 unit vector (direction)" << std::endl;
    ivec3 iv5(5, 3, 2);
    ivec3 unit2 = iv5.unit();
    reportTest("ivec3 unit vector direction", unit2.x == 1 && unit2.y == 1 && unit2.z == 1);
    
    ivec3 iv6(-3, 4, -5);
    ivec3 unit3 = iv6.unit();
    reportTest("ivec3 unit with negatives", unit3.x == -1 && unit3.y == 1 && unit3.z == -1);
    
    ivec3 iv7(0, 0, 0);
    ivec3 unit4 = iv7.unit();
    reportTest("ivec3 zero unit", unit4.x == 0 && unit4.y == 0 && unit4.z == 0);
    
    ivec3 iv8(0, 5, 0);
    ivec3 unit5 = iv8.unit();
    reportTest("ivec3 unit single axis", unit5.x == 0 && unit5.y == 1 && unit5.z == 0);
    
    ivec3 iv9(-7, 0, 0);
    ivec3 unit6 = iv9.unit();
    reportTest("ivec3 unit negative single axis", unit6.x == -1 && unit6.y == 0 && unit6.z == 0);

    // SUMMARY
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