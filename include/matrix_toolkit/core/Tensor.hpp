
#pragma once

#include <vector>
#include <cstddef>
#include <initializer_list>
#include <stdexcept>
#include <limits>
#include <type_traits>

namespace mtk
{

    template <typename T = double>
    class Tensor
    {

    private:
        std::vector<std::size_t> shape_;
        std::vector<std::size_t> strides_;
        std::vector<T> data_;

        // 1. Calculate total number of elements

        std::size_t calculate_size() const
        {

            if (shape_.empty())
            {
                return 0;
            }

            std::size_t total = 1;

            for (const auto dimension : shape_)
            {

                if (dimension == 0)
                {
                    return 0;
                }

                if (total >
                    std::numeric_limits<std::size_t>::max() / dimension)
                {

                    throw std::overflow_error(
                        "Tensor: Size overflow.");
                }

                total *= dimension;
            }

            return total;
        }

        // 2. Calculate row-major strides

        void calculate_strides()
        {

            strides_.resize(shape_.size());

            if (shape_.empty())
            {
                return;
            }

            strides_.back() = 1;

            for (std::size_t i = shape_.size() - 1;
                 i > 0; --i)
            {

                strides_[i - 1] =
                    strides_[i] * shape_[i];
            }
        }

        // 3. Convert multidimensional indices to linear index

        std::size_t calculate_offset(
            std::initializer_list<std::size_t> indices) const
        {

            if (indices.size() != shape_.size())
            {
                throw std::invalid_argument(
                    "Tensor: Incorrect number of indices.");
            }

            std::size_t offset = 0;
            std::size_t dimension = 0;

            for (const auto index : indices)
            {

                if (index >= shape_[dimension])
                {
                    throw std::out_of_range(
                        "Tensor: Index out of range.");
                }

                offset += index * strides_[dimension];
                ++dimension;
            }

            return offset;
        }

    public:
        // 4. Constructors

        Tensor() = default;

        explicit Tensor(
            std::initializer_list<std::size_t> shape,
            const T &value = T{})
            : shape_(shape)
        {

            calculate_strides();

            data_.resize(calculate_size(), value);
        }

        // 5. Basic information

        std::size_t rank() const noexcept
        {
            return shape_.size();
        }

        std::size_t size() const noexcept
        {
            return data_.size();
        }

        bool empty() const noexcept
        {
            return data_.empty();
        }

        const std::vector<std::size_t> &shape() const noexcept
        {
            return shape_;
        }

        // 6. Element access

        T &operator()(
            std::initializer_list<std::size_t> indices)
        {
            return data_[calculate_offset(indices)];
        }

        const T &operator()(
            std::initializer_list<std::size_t> indices) const
        {
            return data_[calculate_offset(indices)];
        }

        template <typename... Indices,
                  typename = std::enable_if_t<
                      (std::is_convertible_v<
                           Indices, std::size_t> &&
                       ...)>>
        T &operator()(Indices... indices)
        {

            return (*this)({static_cast<std::size_t>(indices)...});
        }

        template <typename... Indices,
                  typename = std::enable_if_t<
                      (std::is_convertible_v<
                           Indices, std::size_t> &&
                       ...)>>
        const T &operator()(Indices... indices) const
        {

            return (*this)({static_cast<std::size_t>(indices)...});
        }

        // 7. Data access

        const std::vector<T> &data() const noexcept
        {
            return data_;
        }

        // 8. Basic modification

        void fill(const T &value)
        {
            for (auto &element : data_)
            {
                element = value;
            }
        }
    };

}
