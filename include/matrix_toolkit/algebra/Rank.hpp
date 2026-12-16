
#pragma once

#include "matrix_toolkit/core/Matrix.hpp"

#include <cmath>
#include <algorithm>
#include <cstddef>

namespace mtk {

    int rank(const Matrix<double>& A) {
    Matrix<double> temp = A;

    const std::size_t m = temp.rows();
    const std::size_t n = temp.cols();

    constexpr double offset = 1e-9;

    std::size_t r = 0;

    for (std::size_t l = 0; l < n && r < m; l++) {
        std::size_t p = r;
        for (std::size_t i = r + 1; i < m; i++) {
            if (std::abs(temp(i, l)) > std::abs(temp(p, l))) {
                p = i;
            }
        }
        if (std::abs(temp(p, l)) < offset) {
            continue;
        }
        if (p != r) {
            for (std::size_t j = l; j < n; j++) {
                std::swap(temp(p, j), temp(r, j));
            }
        }
        for (std::size_t i = r + 1; i < m; i++) {
            double frac = temp(i, l) / temp(r, l);
            for (std::size_t j = l; j < n; j++) {
                temp(i, j) -= temp(r, j) * frac;
            }
        }
        r++;
    }

    int res = 0;
    for (std::size_t i = 0; i < m; i++) {
        bool check = true;
        for (std::size_t j = 0; j < n; j++) {
            if (std::abs(temp(i, j)) >= offset) {
                check = false;
                break;
            }
        }
        if (!check) {
            res++;
        }
    }

    return res;
}

} // namespace mtk
