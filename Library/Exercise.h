#pragma once
#include "Matrix.h"
#include "Generator.h"

namespace miit::algebra
{
    /** @brief Абстрактное задание, агрегирующее матрицу и генератор. */
    class Exercise
    {
    protected:
        Matrix<int>& matrix;
        const Generator* const generator; // Указатель на существующий генератор-наследник.

    public:
        /** @brief Связать объекты и заполнить матрицу.
         *  @param matrix Матрица для преобразования.
         *  @param generator Генератор значений.
         */
        Exercise(Matrix<int>& matrix, const Generator& generator);

        /** @brief Виртуальный деструктор. */
        virtual ~Exercise();

        /** @brief Выполнить преобразование матрицы. */
        virtual void solve() = 0;
    };
}
