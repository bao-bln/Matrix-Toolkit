
#pragma once
#include "matrix_toolkit/core/Matrix.hpp"
#include <cmath>
#include <algorithm>
#include <stdexcept>

namespace mtk {

double determinant(const Matrix<double>& A) {

    const std::size_t rows = A.rows();
    const std::size_t cols = A.cols();

    if (rows != cols) {
        throw std::invalid_argument(
            "Determinant: Invalid"
        );
    }

    Matrix<double> temp = A;

    const std::size_t n = temp.rows();

    int s = 1;

    std::size_t k = 0;

    while (k < n - 1) {
        std::size_t p = k;
        for (std::size_t i = k + 1; i < n; i++) {
            if (std::abs(temp(i, k)) > std::abs(temp(p, k))) {
                p = i;
            }
        }

        if (temp(p, k) == 0) {
            return 0;
        }

        if (p != k) {
            for (std::size_t j = 0; j < n; j++) {
                std::swap(temp(k, j), temp(p, j));
            }
            s *= -1;
        }

        for (std::size_t i = k + 1; i < n; i++) {
            double factor = temp(i, k) / temp(k, k);
            for (std::size_t j = k; j < n; j++) {
                temp(i, j) -= factor * temp(k, j);
            }
        }

        k++;
    }

    double ans = s;

    for (std::size_t i = 0; i < n; i++) {
        ans *= temp(i, i);
    }

    return ans;
}

} // namespace mtk
