#pragma once
#include "Matrix.h"
#include <istream>
#include <ostream>

namespace miit::algebra
{
    /** @brief Оператор вывода матрицы в поток.
     *  @param out Выходной поток.
     *  @param matrix Матрица.
     *  @return Ссылка на выходной поток.
     */
    template<typename T>
    std::ostream& operator<<(std::ostream& out, const Matrix<T>& matrix)
    {
        return out << matrix.toString();
    }

    /** @brief Оператор чтения матрицы заданного размера.
     *  @param in Входной поток.
     *  @param matrix Заполняемая матрица.
     *  @return Ссылка на входной поток.
     */
    template<typename T>
    std::istream& operator>>(std::istream& in, Matrix<T>& matrix)
    {
        for (std::size_t i = 0; i < matrix.getRows(); ++i)
        {
            for (std::size_t j = 0; j < matrix.getCols(); ++j)
            {
                if (!(in >> matrix[i][j]))
                {
                    return in;
                }
            }
        }
        return in;
    }
}
