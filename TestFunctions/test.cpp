#include "pch.h"
#include "../../HuaweiInterview/HuaweiInterview/utils.cpp"

namespace MyXorTest {
    TEST(MyXorTest, EmptyArray) {
        char arr[1] = { 0 };
        EXPECT_EQ(my_xor(arr, 0), 0);
    }

    TEST(MyXorTest, SingleElement) {
        char arr[1] = { 0x7F };
        EXPECT_EQ(my_xor(arr, 1), 0x7F);
    }

    TEST(MyXorTest, TwoEqualElements) {
        char arr[2] = { 0xFF, 0xFF };
        EXPECT_EQ(my_xor(arr, 2), 0);
    }

    TEST(MyXorTest, ThreeDifferentElements) {
        char arr[3] = { 1, 2, 3 };
        EXPECT_EQ(my_xor(arr, 3), 0);
    }

    TEST(MyXorTest, KnownPattern) {
        char arr[4] = { 0xAB, 0xCD, 0x00, 0xAB };
        EXPECT_EQ(my_xor(arr, 4), (char)0xCD);
    }

    TEST(MyXorTest, LargeArrayEven) {
        const int N = 10000;
        char* arr = new char[N];
        std::memset(arr, 1, N);
        EXPECT_EQ(my_xor(arr, N), 0);
        delete[] arr;
    }

    TEST(MyXorTest, LargeArrayOdd) {
        const int N = 10000;
        char* arr = new char[N + 1];
        std::memset(arr, 1, N + 1);
        EXPECT_EQ(my_xor(arr, N + 1), 1);
        delete[] arr;
    }

}

namespace PolyEvalTest {

    TEST(PolyEvalTest, ConstantPolynomial) {
        double a[] = { 5 };
        EXPECT_DOUBLE_EQ(polyeval(a, 0, 0.5), 5.0);
    }

    TEST(PolyEvalTest, LinearPolynomial) {
        double a[] = { 2, 3 };
        EXPECT_NEAR(polyeval(a, 1, 0.5), 2 + 3 * 0.5, 1e-12);
    }

    TEST(PolyEvalTest, QuadraticPolynomial) {
        double a[] = { 1, -1, 2 };
        double x = 0.3;
        double expected = 1 - x + 2 * x * x;
        EXPECT_NEAR(polyeval(a, 2, x), expected, 1e-12);
    }

    TEST(PolyEvalTest, QuadraticPolynomial2) {
        double a[] = { 10, 5, 1 };
        double x = 0.8;
        double expected = 10 + 5 * x + 1 * x * x;
        EXPECT_NEAR(polyeval(a, 2, x), expected, 1e-12);
    }

    TEST(PolyEvalTest, ZeroPolynomial) {
        double a[] = { 0, 0, 0 };
        EXPECT_DOUBLE_EQ(polyeval(a, 2, 0.5), 0.0);
    }

    TEST(PolyEvalTest, LargeDegreePolynomial) {
        const int n = 10000;
        double* a = new double[n];
        for (int i = 0; i < n; ++i) a[i] = 1.0 / (i + 1);
        double x = 0.5;
 
        double result = polyeval(a, n-1, x);
        EXPECT_TRUE(std::isfinite(result));
        delete[] a;
    }
}

namespace RationalTest {

    TEST(RationalTest, ZeroCompare) {
        Rational a(0, 1);
        Rational b(0, 7);
        EXPECT_TRUE(a == b);
    }

    TEST(RationalTest, AdditionSimple) {
        Rational a(1, 2);
        Rational b(1, 3);
        Rational c = a + b;
        EXPECT_TRUE(c == Rational(5, 6));
    }

    TEST(RationalTest, AdditionWithReduction) {
        Rational a(2, 4);
        Rational b(2, 4);
        Rational c = a + b;
 
        EXPECT_TRUE(c == Rational(1, 1));
    }

    TEST(RationalTest, AdditionNegative) {
        Rational a(-1, 2);
        Rational b(1, 2);
        Rational c = a + b;
        EXPECT_TRUE(c == Rational(0, 1));
    }

    TEST(RationalTest, AdditionDifferentDenominators) {
        Rational a(3, 4);
        Rational b(2, 5);
        Rational c = a + b;
 
        EXPECT_TRUE(c == Rational(23, 20));
    }

    TEST(RationalTest, AdditionZero) {
        Rational a(0, 1);
        Rational b(5, 7);
        Rational c = a + b;
        EXPECT_TRUE(c == Rational(5, 7));
    }
}


bool vectors_equal(const double* a, const double* b, int n, double tol = 1e-12) {
    for (int i = 0; i < n; ++i) {
        if (std::fabs(a[i] - b[i]) > tol) return false;
    }
    return true;
}

namespace MatrixOnVector {
    TEST(MulTest, IdentityMatrix) {
        int n = 3;
        double A[] = { 1,0,0,
                      0,1,0,
                      0,0,1 };
        double b[] = { 5, -3, 2 };
        double expected[] = { 5, -3, 2 };
        double x[3] = { 0 };
        mul(A, b, x, n);
        EXPECT_TRUE(vectors_equal(x, expected, n));
    }

    TEST(MulTest, ZeroMatrix) {
        int n = 4;
        double A[16] = { 0 };
        double b[] = { 1,2,3,4 };
        double expected[4] = { 0,0,0,0 };
        double x[4] = { 0 };
        mul(A, b, x, n);
        EXPECT_TRUE(vectors_equal(x, expected, n));
    }

    TEST(MulTest, SimpleMatrix) {
        int n = 2;
        double A[] = { 1,2,
                      3,4 };
        double b[] = { 1,1 };
        double expected[] = { 3,7 };
        double x[2] = { 0 };
        mul(A, b, x, n);
        EXPECT_TRUE(vectors_equal(x, expected, n));
    }

    TEST(MulTest, RandomMatrix) {
        int n = 5;
        double A[] = {
            1,0,2,1,3,
            0,1,4,0,2,
            5,1,1,3,0,
            2,0,1,2,1,
            0,3,0,1,4
        };
        double b[] = { 1,2,3,4,5 };
        double expected[] = {
            1 * 1 + 0 * 2 + 2 * 3 + 1 * 4 + 3 * 5,
            0 * 1 + 1 * 2 + 4 * 3 + 0 * 4 + 2 * 5,
            5 * 1 + 1 * 2 + 1 * 3 + 3 * 4 + 0 * 5,
            2 * 1 + 0 * 2 + 1 * 3 + 2 * 4 + 1 * 5,
            0 * 1 + 3 * 2 + 0 * 3 + 1 * 4 + 4 * 5
        };
        double x[5] = { 0 };
        mul(A, b, x, n);
        EXPECT_TRUE(vectors_equal(x, expected, n));
    }
}


namespace LMatrixEq {

    TEST(LSolveTest, IdentityMatrix) {
        int n = 3;
        double L[] = {
            1, 0, 0,
            0, 1, 0,
            0, 0, 1
        };
        double b[] = { 1, 2, 3 };
        double x[3] = { 0 };
        forward_substitution(L, b, x, n);
        EXPECT_TRUE(vectors_equal(x, b, n));
    }

    TEST(LSolveTest, SimpleLowerTriangular) {
        int n = 3;
        double L[] = {
            1, 0, 0,
            2, 3, 0,
            4, 5, 6
        };
        double b[] = { 1, 8, 32 };
        double expected[] = { 1, 2, 3 };
        double x[3] = { 0 };
        forward_substitution(L, b, x, n);
        EXPECT_TRUE(vectors_equal(x, expected, n));
    }

    TEST(LSolveTest, ZeroVectorB) {
        int n = 4;
        double L[] = {
            1, 0, 0, 0,
            2, 2, 0, 0,
            3, 4, 3, 0,
            5, 6, 7, 4
        };
        double b[] = { 0, 0, 0, 0 };
        double expected[] = { 0, 0, 0, 0 };
        double x[4] = { 0 };
        forward_substitution(L, b, x, n);
        EXPECT_TRUE(vectors_equal(x, expected, n));
    }

    TEST(LSolveTest, SingleElement) {
        int n = 1;
        double L[] = { 2 };
        double b[] = { 4 };
        double x[1] = { 0 };
        forward_substitution(L, b, x, n);
        EXPECT_DOUBLE_EQ(x[0], 2.0);
    }

    TEST(LSolveTest, NegativeElements) {
        int n = 2;
        double L[] = {
            3, 0,
            -1, 2
        };
        double b[] = { 9, 1 };
        double expected[] = { 3, 2 };
        double x[2] = { 0 };
        forward_substitution(L, b, x, n);
        EXPECT_TRUE(vectors_equal(x, expected, n));
    }
}

namespace LMatrixEq_colmaj {
    TEST(LSolveTest_colmaj, IdentityMatrix) {
        int n = 3;
        double L[] = {
            1, 0, 0,
            0, 1, 0,
            0, 0, 1
        };
        double b[] = { 1, 2, 3 };
        double x[3] = { 0 };
        forward_substitution_col_maj(L, b, x, n);
        EXPECT_TRUE(vectors_equal(x, b, n));
    }

    TEST(LSolveTest_colmaj, SimpleLowerTriangular) {
        int n = 3;
        double L[] = {
            1, 2, 4,
            0, 3, 5,
            0, 0, 6
        };
        double b[] = { 1, 8, 32 };
        double expected[] = { 1, 2, 3 };
        double x[3] = { 0 };
        forward_substitution_col_maj(L, b, x, n);
        EXPECT_TRUE(vectors_equal(x, expected, n));
    }

    TEST(LSolveTest_colmaj, ZeroVectorB) {
        int n = 4;
        double L[] = {
            1, 0, 0, 0,
            2, 2, 0, 0,
            3, 4, 3, 0,
            5, 6, 7, 4
        };
        double b[] = { 0, 0, 0, 0 };
        double expected[] = { 0, 0, 0, 0 };
        double x[4] = { 0 };
        forward_substitution_col_maj(L, b, x, n);
        EXPECT_TRUE(vectors_equal(x, expected, n));
    }

    TEST(LSolveTest_colmaj, SingleElement) {
        int n = 1;
        double L[] = { 2 };
        double b[] = { 4 };
        double x[1] = { 0 };
        forward_substitution_col_maj(L, b, x, n);
        EXPECT_DOUBLE_EQ(x[0], 2.0);
    }

    TEST(LSolveTest_colmaj, NegativeElements) {
        int n = 2;
        double L[] = {
            3, -1,
            0, 2
        };
        double b[] = { 9, 1 };
        double expected[] = { 3, 2 };
        double x[2] = { 0 };
        forward_substitution_col_maj(L, b, x, n);
        EXPECT_TRUE(vectors_equal(x, expected, n));
    }
}