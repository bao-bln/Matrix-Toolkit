
#include <cassert>
#include <iostream>

#include <matrix_toolkit/core/Matrix.hpp>
#include <matrix_toolkit/core/Vector.hpp>
#include <matrix_toolkit/core/Tensor.hpp>

int main()
{

    std::cout << "Running Core Tests...\n";

    // =====================================
    // Matrix tests
    // =====================================

    mtk::Matrix<double> A = {
        {1, 2},
        {3, 4}};

    assert(A.rows() == 2);
    assert(A.cols() == 2);
    assert(A.size() == 4);
    assert(A(0, 0) == 1);
    assert(A(1, 1) == 4);

    A(0, 0) = 10;
    assert(A(0, 0) == 10);

    // =====================================
    // Vector tests
    // =====================================

    mtk::Vector<double> v = {1, 2, 3};

    assert(v.size() == 3);
    assert(v[0] == 1);
    assert(v(2) == 3);

    v.fill(5);

    assert(v[0] == 5);
    assert(v[2] == 5);

    // =====================================
    // Tensor tests
    // =====================================

    mtk::Tensor<double> T({2, 3, 4});

    assert(T.rank() == 3);
    assert(T.size() == 24);

    T(1, 2, 3) = 100;

    assert(T(1, 2, 3) == 100);

    std::cout << "All Core Tests Passed!\n";

    return 0;
}
