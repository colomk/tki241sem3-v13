#pragma once
#include "Exercise.h"

namespace miit::algebra
{
    /** @brief Вариант 13, пункт 2: удалить столбцы с четным первым элементом. */
    class Task2 : public Exercise
    {
    public:
        /** @brief Создать задание и заполнить матрицу.
         *  @param matrix Матрица для преобразования.
         *  @param generator Генератор значений.
         */
        Task2(Matrix<int>& matrix, const Generator& generator);

        /** @brief Удалить подходящие столбцы, сохраняя порядок остальных. */
        void solve() override;
    };
}
