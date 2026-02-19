#include "../Matrix.hpp"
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
    std::cout << "matrix test suite" << std::endl;
    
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
    
    // symmetric matrix transpose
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