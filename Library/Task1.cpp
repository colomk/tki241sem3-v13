#include "Task1.h"
#include <cstdlib>

namespace miit::algebra
{
    Task1::Task1(Matrix<int>& matrix, const Generator& generator)
        : Exercise(matrix, generator)
    {
    }

    void Task1::solve()
    {
        if (matrix.getRows() == 0)
        {
            return;
        }

        for (std::size_t j = 0; j < matrix.getCols(); ++j)
        {
            int maximum = matrix[0][j];
            // Сначала ищем максимум в исходном столбце, сохраняя знак.
            for (std::size_t i = 1; i < matrix.getRows(); ++i)
            {
                if (std::llabs(static_cast<long long>(matrix[i][j])) >
                    std::llabs(static_cast<long long>(maximum)))
                {
                    maximum = matrix[i][j];
                }
            }

            // Затем заменяем все четные (в том числе отрицательные и нули).
            for (std::size_t i = 0; i < matrix.getRows(); ++i)
            {
                if (matrix[i][j] % 2 == 0)
                {
                    matrix[i][j] = maximum;
                }
            }
        }
    }
}
