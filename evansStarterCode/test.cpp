#include "vec.hpp"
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
    std::cout << "linear algebra library test suite" << std::endl;
    
    // VEC2 CONSTRUCTION
    std::cout << "\nvec2 construction" << std::endl;
    vec2 v1;
    reportTest("vec2 default constructor", v1.x == 0.0f && v1.y == 0.0f);
    vec2 v2(3.0f, 4.0f);
    reportTest("vec2 parameterized constructor", v2.x == 3.0f && v2.y == 4.0f);
    vec2 v3(v2);
    reportTest("vec2 copy constructor", v3.x == 3.0f && v3.y == 4.0f);
    
    // VEC2 ASSIGNMENT
    std::cout << "\nvec2 assignment" << std::endl;
    vec2 v4(1.0f, 2.0f);
    vec2 v5(3.0f, 4.0f);
    v4 = v5;
    reportTest("vec2 assignment operator", v4.x == 3.0f && v4.y == 4.0f);
    v4 = v4;
    reportTest("vec2 self-assignment", v4.x == 3.0f && v4.y == 4.0f);
    
    // VEC2 EQUALITY
    std::cout << "\nvec2 equality" << std::endl;
    vec2 v6(1.0f, 2.0f);
    vec2 v7(1.0f, 2.0f);
    vec2 v8(3.0f, 4.0f);
    reportTest("vec2 equality (same)", v6 == v7);
    reportTest("vec2 equality (different)", !(v6 == v8));
    
    // VEC2 ADDITION
    std::cout << "\nvec2 addition" << std::endl;
    vec2 v9(1.0f, 2.0f);
    vec2 v10(3.0f, 4.0f);
    vec2 result1 = v9 + v10;
    reportTest("vec2 addition", result1.x == 4.0f && result1.y == 6.0f);
    reportTest("vec2 addition doesn't modify operands", v9.x == 1.0f && v9.y == 2.0f);
    
    // VEC2 SUBTRACTION
    std::cout << "\nvec2 subtraction" << std::endl;
    vec2 v11(5.0f, 7.0f);
    vec2 v12(2.0f, 3.0f);
    vec2 result2 = v11 - v12;
    reportTest("vec2 subtraction", result2.x == 3.0f && result2.y == 4.0f);
    
    // VEC2 SCALAR MULTIPLICATION
    std::cout << "\nvec2 scalar multiplication" << std::endl;
    vec2 v13(2.0f, 3.0f);
    vec2 result3 = v13 * 3.0f;
    reportTest("vec2 scalar multiplication", result3.x == 6.0f && result3.y == 9.0f);
    
    // VEC2 DOT PRODUCT
    std::cout << "\nvec2 dot product" << std::endl;
    vec2 v14(2.0f, 3.0f);
    vec2 v15(4.0f, 5.0f);
    float result4 = v14.dot(v15);
    reportTest("vec2 dot product", result4 == 23.0f);
    
    // VEC2 MAGNITUDE
    std::cout << "\nvec2 magnitude" << std::endl;
    vec2 v16(3.0f, 4.0f);
    float mag1 = v16.magnitude();
    reportTest("vec2 magnitude", floatEquals(mag1, 5.0f));
    vec2 v17(0.0f, 0.0f);
    reportTest("vec2 zero magnitude", v17.magnitude() == 0.0f);
    
    // VEC2 UNIT
    std::cout << "\nvec2 unit vector" << std::endl;
    vec2 v18(3.0f, 4.0f);
    vec2 unit1 = v18.unit();
    reportTest("vec2 unit vector", floatEquals(unit1.x, 0.6f) && floatEquals(unit1.y, 0.8f));
    reportTest("vec2 unit magnitude is 1", floatEquals(unit1.magnitude(), 1.0f));
    vec2 v19(0.0f, 0.0f);
    vec2 zeroUnit1 = v19.unit();
    reportTest("vec2 zero unit vector", zeroUnit1.x == 0.0f && zeroUnit1.y == 0.0f);
    
    // VEC2 ARRAY ACCESS
    std::cout << "\nvec2 array access" << std::endl;
    vec2 v20(5.0f, 7.0f);
    reportTest("vec2 array access [0]", v20[0] == 5.0f);
    reportTest("vec2 array access [1]", v20[1] == 7.0f);
    v20[0] = 10.0f;
    reportTest("vec2 array access modification", v20.x == 10.0f);
    reportTest("vec2 array access out of bounds", v20[5] == v20[0]);
    
    // VEC2 COMPOUND ASSIGNMENT
    std::cout << "\nvec2 compound assignment" << std::endl;
    vec2 v21(1.0f, 2.0f);
    vec2 v22(3.0f, 4.0f);
    v21 += v22;
    reportTest("vec2 += operator", v21.x == 4.0f && v21.y == 6.0f);
    vec2 v23(10.0f, 8.0f);
    vec2 v24(3.0f, 2.0f);
    v23 -= v24;
    reportTest("vec2 -= operator", v23.x == 7.0f && v23.y == 6.0f);
    vec2 v25(2.0f, 3.0f);
    v25 *= 4.0f;
    reportTest("vec2 *= operator", v25.x == 8.0f && v25.y == 12.0f);
    
    // IVEC2 CONSTRUCTION
    std::cout << "\nivec2 construction" << std::endl;
    ivec2 iv1;
    reportTest("ivec2 default constructor", iv1.x == 0 && iv1.y == 0);
    ivec2 iv2(3, 4);
    reportTest("ivec2 parameterized constructor", iv2.x == 3 && iv2.y == 4);
    
    // IVEC2 OPERATIONS
    std::cout << "\nivec2 operations" << std::endl;
    ivec2 iv3(2, 3);
    ivec2 iv4(4, 5);
    ivec2 sum1 = iv3 + iv4;
    reportTest("ivec2 addition", sum1.x == 6 && sum1.y == 8);
    ivec2 scaled1 = iv3 * 3;
    reportTest("ivec2 scalar multiplication", scaled1.x == 6 && scaled1.y == 9);
    int dot1 = iv3.dot(iv4);
    reportTest("ivec2 dot product", dot1 == 23);
    
    // IVEC2 MAGNITUDE
    std::cout << "\nivec2 magnitude (manhattan)" << std::endl;
    ivec2 iv5(3, 4);
    float mag2 = iv5.magnitude();
    reportTest("ivec2 manhattan magnitude", floatEquals(mag2, 7.0f));
    ivec2 iv6(-3, 4);
    reportTest("ivec2 manhattan with negative", floatEquals(iv6.magnitude(), 7.0f));
    
    // IVEC2 UNIT
    std::cout << "\nivec2 unit vector" << std::endl;
    ivec2 iv7(5, 3);
    ivec2 unit2 = iv7.unit();
    reportTest("ivec2 unit vector direction", unit2.x == 1 && unit2.y == 1);
    ivec2 iv8(-3, 4);
    ivec2 unit3 = iv8.unit();
    reportTest("ivec2 unit with negative", unit3.x == -1 && unit3.y == 1);
    ivec2 iv9(0, 0);
    ivec2 unit4 = iv9.unit();
    reportTest("ivec2 zero unit", unit4.x == 0 && unit4.y == 0);
    
    // VEC3 CONSTRUCTION
    std::cout << "\nvec3 construction" << std::endl;
    vec3 v26;
    reportTest("vec3 default constructor", v26.x == 0.0f && v26.y == 0.0f && v26.z == 0.0f);
    vec3 v27(1.0f, 2.0f, 3.0f);
    reportTest("vec3 parameterized constructor", v27.x == 1.0f && v27.y == 2.0f && v27.z == 3.0f);
    vec3 v28(v27);
    reportTest("vec3 copy constructor", v28.x == 1.0f && v28.y == 2.0f && v28.z == 3.0f);
    
    // VEC3 OPERATIONS
    std::cout << "\nvec3 operations" << std::endl;
    vec3 v29(1.0f, 2.0f, 3.0f);
    vec3 v30(4.0f, 5.0f, 6.0f);
    vec3 sum2 = v29 + v30;
    reportTest("vec3 addition", sum2.x == 5.0f && sum2.y == 7.0f && sum2.z == 9.0f);
    vec3 diff1 = v30 - v29;
    reportTest("vec3 subtraction", diff1.x == 3.0f && diff1.y == 3.0f && diff1.z == 3.0f);
    vec3 scaled2 = v29 * 2.0f;
    reportTest("vec3 scalar multiplication", scaled2.x == 2.0f && scaled2.y == 4.0f && scaled2.z == 6.0f);
    
    // VEC3 DOT PRODUCT
    std::cout << "\nvec3 dot product" << std::endl;
    vec3 v31(1.0f, 2.0f, 3.0f);
    vec3 v32(4.0f, 5.0f, 6.0f);
    float dot2 = v31.dot(v32);
    reportTest("vec3 dot product", floatEquals(dot2, 32.0f));
    
    // VEC3 CROSS PRODUCT
    std::cout << "\nvec3 cross product" << std::endl;
    vec3 v33(1.0f, 0.0f, 0.0f);
    vec3 v34(0.0f, 1.0f, 0.0f);
    vec3 cross1 = v33.cross(v34);
    reportTest("vec3 cross product i x j", floatEquals(cross1.x, 0.0f) && floatEquals(cross1.y, 0.0f) && floatEquals(cross1.z, 1.0f));
    vec3 v35(2.0f, 3.0f, 4.0f);
    vec3 v36(5.0f, 6.0f, 7.0f);
    vec3 cross2 = v35.cross(v36);
    reportTest("vec3 cross product general", floatEquals(cross2.x, -3.0f) && floatEquals(cross2.y, 6.0f) && floatEquals(cross2.z, -3.0f));
    
    //VEC3 MAGNITUDE
    std::cout << "\nvec3 magnitude" << std::endl;
    vec3 v37(2.0f, 3.0f, 6.0f);
    float mag3 = v37.magnitude();
    reportTest("vec3 magnitude", floatEquals(mag3, 7.0f));
    
    // VEC3 UNIT
    std::cout << "\nvec3 unit vector" << std::endl;
    vec3 v38(2.0f, 3.0f, 6.0f);
    vec3 unit5 = v38.unit();
    reportTest("vec3 unit magnitude is 1", floatEquals(unit5.magnitude(), 1.0f));
    vec3 v39(0.0f, 0.0f, 0.0f);
    vec3 zeroUnit2 = v39.unit();
    reportTest("vec3 zero unit vector", zeroUnit2.x == 0.0f && zeroUnit2.y == 0.0f && zeroUnit2.z == 0.0f);
    
    // VEC3 ARRAY ACCESS
    std::cout << "\nvec3 array access" << std::endl;
    vec3 v40(5.0f, 7.0f, 9.0f);
    reportTest("vec3 array access [0]", v40[0] == 5.0f);
    reportTest("vec3 array access [1]", v40[1] == 7.0f);
    reportTest("vec3 array access [2]", v40[2] == 9.0f);
    v40[2] = 11.0f;
    reportTest("vec3 array access modification", v40.z == 11.0f);
    
    //VEC3 COMPOUND ASSIGNMENT
    std::cout << "\nvec3 compound assignment" << std::endl;
    vec3 v41(1.0f, 2.0f, 3.0f);
    vec3 v42(4.0f, 5.0f, 6.0f);
    v41 += v42;
    reportTest("vec3 += operator", v41.x == 5.0f && v41.y == 7.0f && v41.z == 9.0f);
    vec3 v43(10.0f, 8.0f, 6.0f);
    v43 *= 2.0f;
    reportTest("vec3 *= operator", v43.x == 20.0f && v43.y == 16.0f && v43.z == 12.0f);
    
    // IVEC3 OPERATIONS
    std::cout << "\nivec3 operations" << std::endl;
    ivec3 iv10(1, 2, 3);
    ivec3 iv11(4, 5, 6);
    ivec3 sum3 = iv10 + iv11;
    reportTest("ivec3 addition", sum3.x == 5 && sum3.y == 7 && sum3.z == 9);
    int dot3 = iv10.dot(iv11);
    reportTest("ivec3 dot product", dot3 == 32);
    
    // IVEC3 MAGNITUDE
    std::cout << "\nivec3 magnitude (manhattan)" << std::endl;
    ivec3 iv12(3, 4, 5);
    float mag4 = iv12.magnitude();
    reportTest("ivec3 manhattan magnitude", floatEquals(mag4, 12.0f));
    
    // IVEC3 CROSS PRODUCT
    std::cout << "\nivec3 cross product" << std::endl;
    ivec3 iv13(1, 0, 0);
    ivec3 iv14(0, 1, 0);
    ivec3 cross3 = iv13.cross(iv14);
    reportTest("ivec3 cross product", cross3.x == 0 && cross3.y == 0 && cross3.z == 1);
    
    // MATRIX CONSTRUCTION
    std::cout << "\nmatrix construction" << std::endl;
    Matrix m1;
    Matrix m1Expected;
    reportTest("matrix default constructor", m1 == m1Expected);
    
    float data1[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    Matrix m2(data1);
    Matrix m3(m2);
    reportTest("matrix copy constructor", m3 == m2);
    
    // MATRIX ASSIGNMENT
    std::cout << "\nmatrix assignment" << std::endl;
    Matrix m4;
    m4 = m2;
    reportTest("matrix assignment operator", m4 == m2);
    
    m4 = m4;
    reportTest("matrix self-assignment", m4 == m2);
    
    // MATRIX EQUALITY
    std::cout << "\nmatrix equality" << std::endl;
    float data2[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    Matrix m5(data2);
    Matrix m6(data2);
    reportTest("matrix equality (same)", m5 == m6);
    
    float data3[3][3] = {{9, 8, 7}, {6, 5, 4}, {3, 2, 1}};
    Matrix m7(data3);
    reportTest("matrix equality (different)", !(m5 == m7));
    
    // MATRIX MULTIPLICATION
    std::cout << "\nmatrix multiplication" << std::endl;
    float dataA[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    float dataB[3][3] = {{9, 8, 7}, {6, 5, 4}, {3, 2, 1}};
    Matrix mA(dataA);
    Matrix mB(dataB);
    Matrix mResult = mA * mB;
    
    float expected1[3][3] = {{30, 24, 18}, {84, 69, 54}, {138, 114, 90}};
    Matrix mExpected1(expected1);
    reportTest("matrix multiplication result", mResult == mExpected1);
    
    // identity matrix test
    float identity[3][3] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
    Matrix mIdentity(identity);
    Matrix mIdentityResult = mA * mIdentity;
    reportTest("matrix multiply by identity", mA == mIdentityResult);
    
    // zero matrix test
    float zeros[3][3] = {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}};
    Matrix mZero(zeros);
    Matrix mZeroResult = mA * mZero;
    reportTest("matrix multiply by zero", mZero == mZeroResult);
    
    // MATRIX TRANSPOSE
    std::cout << "\nmatrix transpose" << std::endl;
    float dataT[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    Matrix mT(dataT);
    Matrix mTranspose = mT.transpose();
    
    float expectedT[3][3] = {{1, 4, 7}, {2, 5, 8}, {3, 6, 9}};
    Matrix mExpectedT(expectedT);
    reportTest("matrix transpose result", mTranspose == mExpectedT);
    
    // transpose of transpose should equal original
    Matrix mDoubleTranspose = mTranspose.transpose();
    reportTest("matrix double transpose equals original", mT == mDoubleTranspose);
    
    //symmetric matrix transpose
    float symmetric[3][3] = {{1, 2, 3}, {2, 4, 5}, {3, 5, 6}};
    Matrix mSymmetric(symmetric);
    Matrix mSymmetricTranspose = mSymmetric.transpose();
    reportTest("matrix symmetric transpose equals original", mSymmetric == mSymmetricTranspose);
    
    // identity transpose
    Matrix mIdentityTranspose = mIdentity.transpose();
    reportTest("matrix identity transpose equals identity", mIdentity == mIdentityTranspose);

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