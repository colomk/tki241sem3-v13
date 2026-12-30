#pragma once
#include "Exercise.h"

namespace miit::algebra
{
    /** @brief Вариант 13, пункт 1: заменить четные числа максимумом по модулю своего столбца. */
    class Task1 : public Exercise
    {
    public:
        /** @brief Создать задание и заполнить матрицу.
         *  @param matrix Матрица для преобразования.
         *  @param generator Генератор значений.
         */
        Task1(Matrix<int>& matrix, const Generator& generator);

        /** @brief Найти максимум по модулю каждого столбца и заменить четные элементы. */
        void solve() override;
    };
}
