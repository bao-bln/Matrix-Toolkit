
#include <iostream>
#include <cassert>
#include <cmath>
#include <stdexcept>

#include "matrix_toolkit/algebra/Determinant.hpp"

using namespace std;
using namespace mtk;

// So sánh hai số thực có xét sai số
bool approximately_equal(double a, double b, double eps = 1e-9) {
    return abs(a - b) < eps;
}

int main() {

    // Test 1: Ma trận 1x1
    {
        Matrix<double> A {
            {5}
        };

        assert(approximately_equal(determinant(A), 5));
    }

    // Test 2: Ma trận 2x2
    {
        Matrix<double> A {
            {1, 2},
            {3, 4}
        };

        assert(approximately_equal(determinant(A), -2));
    }

    // Test 3: Ma trận cần hoán đổi hàng
    {
        Matrix<double> A {
            {0, 1},
            {1, 0}
        };

        assert(approximately_equal(determinant(A), -1));
    }

    // Test 4: Ma trận suy biến
    {
        Matrix<double> A {
            {1, 2},
            {2, 4}
        };

        assert(approximately_equal(determinant(A), 0));
    }

    // Test 5: Ma trận 3x3
    {
        Matrix<double> A {
            {1, 2, 3},
            {4, 5, 6},
            {7, 8, 10}
        };

        assert(approximately_equal(determinant(A), -3));
    }

    // Test 6: Ma trận không vuông
    {
        Matrix<double> A {
            {1, 2, 3},
            {4, 5, 6}
        };

        bool exception_thrown = false;

        try {
            determinant(A);
        }
        catch (const invalid_argument&) {
            exception_thrown = true;
        }

        assert(exception_thrown);
    }

    cout << "All determinant tests passed!\n";

    return 0;
}
