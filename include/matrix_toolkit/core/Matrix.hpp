
#pragma once

#include <vector>
#include <cstddef>
#include <initializer_list>
#include <stdexcept>

namespace mtk
{

    template <typename T = double>
    class Matrix
    {
    private:
        std::size_t rows_;
        std::size_t cols_;
        std::vector<T> data_;

    public:
        // 1. Constructors

        Matrix()
            : rows_(0), cols_(0) {}

        Matrix(std::size_t rows, std::size_t cols, const T &value = T{})
            : rows_(rows),
              cols_(cols),
              data_(rows * cols, value) {}

        Matrix(std::initializer_list<std::initializer_list<T>> values)
            : rows_(values.size()),
              cols_(values.size() ? values.begin()->size() : 0)
        {

            for (const auto &row : values)
            {
                if (row.size() != cols_)
                {
                    throw std::invalid_argument(
                        "Matrix: All rows must have the same number of elements.");
                }

                data_.insert(data_.end(), row.begin(), row.end());
            }
        }

        // 2. Basic information

        std::size_t rows() const noexcept
        {
            return rows_;
        }

        std::size_t cols() const noexcept
        {
            return cols_;
        }

        std::size_t size() const noexcept
        {
            return data_.size();
        }

        bool empty() const noexcept
        {
            return data_.empty();
        }

        // 3. Element access

        T &operator()(std::size_t row, std::size_t col)
        {
            if (row >= rows_ || col >= cols_)
            {
                throw std::out_of_range("Matrix: Index out of range.");
            }

            return data_[row * cols_ + col];
        }

        const T &operator()(std::size_t row, std::size_t col) const
        {
            if (row >= rows_ || col >= cols_)
            {
                throw std::out_of_range("Matrix: Index out of range.");
            }

            return data_[row * cols_ + col];
        }

        // 4. Data access

        const std::vector<T> &data() const noexcept
        {
            return data_;
        }

        // 5. Basic modification

        void fill(const T &value)
        {
            for (auto &element : data_)
            {
                element = value;
            }
        }
    };

}
