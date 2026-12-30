#pragma once
#include "Matrix.h"
#include <stdexcept>
#include <utility>

namespace miit::algebra
{
    template<typename T>
    Matrix<T>::Matrix() = default;

    template<typename T>
    Matrix<T>::Matrix(const std::size_t rows, const std::size_t cols)
        : data(rows, std::vector<T>(cols)), rows(rows), columns(cols)
    {
    }

    template<typename T>
    Matrix<T>::Matrix(const Matrix& other) = default;

    template<typename T>
    Matrix<T>::Matrix(Matrix&& other) noexcept
        : data(std::move(other.data)), rows(other.rows), columns(other.columns)
    {
        other.data.clear();
        other.rows = 0;
        other.columns = 0;
    }

    template<typename T>
    Matrix<T>::~Matrix() = default;

    template<typename T>
    Matrix<T>& Matrix<T>::operator=(const Matrix& other) = default;

    template<typename T>
    Matrix<T>& Matrix<T>::operator=(Matrix&& other) noexcept
    {
        if (this != &other)
        {
            data = std::move(other.data);
            rows = other.rows;
            columns = other.columns;
            other.data.clear();
            other.rows = 0;
            other.columns = 0;
        }
        return *this;
    }

    template<typename T>
    std::size_t Matrix<T>::getRows() const
    {
        return rows;
    }

    template<typename T>
    std::size_t Matrix<T>::getCols() const
    {
        return columns;
    }

    template<typename T>
    std::vector<T>& Matrix<T>::operator[](const std::size_t row)
    {
        return data.at(row);
    }

    template<typename T>
    const std::vector<T>& Matrix<T>::operator[](const std::size_t row) const
    {
        return data.at(row);
    }

    template<typename T>
    bool Matrix<T>::operator==(const Matrix& other) const
    {
        return rows == other.rows && columns == other.columns && data == other.data;
    }

    template<typename T>
    void Matrix<T>::fill(const Generator& generator)
    {
        for (std::size_t i = 0; i < getRows(); ++i)
        {
            for (std::size_t j = 0; j < getCols(); ++j)
            {
                data[i][j] = static_cast<T>(generator.generate());
            }
        }
    }

    template<typename T>
    void Matrix<T>::removeColumn(const std::size_t column)
    {
        if (column >= columns)
        {
            throw std::out_of_range("Неверный индекс столбца");
        }
        for (auto& row : data)
        {
            row.erase(row.begin() +
                static_cast<typename std::vector<T>::difference_type>(column));
        }
        --columns;
    }

    template<typename T>
    std::string Matrix<T>::toString() const
    {
        std::string result;
        for (std::size_t i = 0; i < getRows(); ++i)
        {
            for (std::size_t j = 0; j < getCols(); ++j)
            {
                if (j != 0)
                {
                    result += '\t';
                }
                result += std::to_string(data[i][j]);
            }
            result += '\n';
        }
        return result;
    }
}
