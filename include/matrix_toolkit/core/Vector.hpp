
#pragma once

#include <vector>
#include <cstddef>
#include <initializer_list>
#include <stdexcept>

namespace mtk
{

    template <typename T = double>
    class Vector
    {

    private:
        std::size_t size_;
        std::vector<T> data_;

    public:
        // 1. Constructors

        Vector()
            : size_(0) {}

        Vector(std::size_t size, const T &value = T{})
            : size_(size),
              data_(size, value) {}

        Vector(std::initializer_list<T> values)
            : size_(values.size()),
              data_(values) {}

        // 2. Basic information

        std::size_t size() const noexcept
        {
            return size_;
        }

        bool empty() const noexcept
        {
            return size_ == 0;
        }

        // 3. Element access

        T &operator[](std::size_t index)
        {
            if (index >= size_)
            {
                throw std::out_of_range(
                    "Vector: Index out of range.");
            }

            return data_[index];
        }

        const T &operator[](std::size_t index) const
        {
            if (index >= size_)
            {
                throw std::out_of_range(
                    "Vector: Index out of range.");
            }

            return data_[index];
        }

        T &operator()(std::size_t index)
        {
            return (*this)[index];
        }

        const T &operator()(std::size_t index) const
        {
            return (*this)[index];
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
