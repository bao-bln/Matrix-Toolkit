#include <iostream>
#include <matrix_toolkit/core/Matrix.hpp>
#include <matrix_toolkit/core/Tensor.hpp>
#include <matrix_toolkit/core/Vector.hpp>

using namespace mtk;
using namespace std;

int main()
{
    cout << "Matrix Toolkit Core \n";
    mtk::Matrix<double> A = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    cout << "Matrix A: \n";
    for (std::size_t i = 0; i < A.rows(); ++i)
    {
        for (std::size_t j = 0; j < A.cols(); ++j)
        {
            cout << A(i, j) << " ";
        }
        cout << "\n";
    }

    mtk::Vector<double> v = {1, 2, 3};
    cout << "Vector v: \n";
    for (std::size_t i = 0; i < v.size(); ++i)
    {
        cout << v(i) << " ";
    }
    cout << "\n";

    mtk::Tensor<double> T({2, 3, 4});
    T(2, 3, 4) = 100;
    cout << "Tensor: \n";
    cout << "Rank: " << T.rank() << "\n";
    cout << "Size: " << T.size() << "\n";

    return 0;
}
