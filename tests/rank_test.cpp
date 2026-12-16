
#include <iostream>
#include <cassert>

#include "matrix_toolkit/algebra/Rank.hpp"

using namespace mtk;

void test_rank() {

    // Test 1: 1x1 matrix
    {
        Matrix<double> A = {
            {5}
        };

        assert(rank(A) == 1);
    }

    // Test 2: Full-rank square matrix
    {
        Matrix<double> A = {
            {1, 2},
            {3, 4}
        };

        assert(rank(A) == 2);
    }

    // Test 3: Rank-deficient matrix
    {
        Matrix<double> A = {
            {1, 2},
            {2, 4}
        };

        assert(rank(A) == 1);
    }

    // Test 4: Zero matrix
    {
        Matrix<double> A = {
            {0, 0, 0},
            {0, 0, 0}
        };

        assert(rank(A) == 0);
    }

    // Test 5: First column is entirely zero
    {
        Matrix<double> A = {
            {0, 1, 2, 3},
            {0, 2, 4, 6},
            {0, 0, 1, 2}
        };

        assert(rank(A) == 2);
    }

    // Test 6: Rectangular full-rank matrix
    {
        Matrix<double> A = {
            {1, 0, 0},
            {0, 1, 0}
        };

        assert(rank(A) == 2);
    }
}

int main() {
    test_rank();

    std::cout << "All Rank tests passed!\n";

    return 0;
}
