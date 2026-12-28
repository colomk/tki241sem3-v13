#include "Task2.h"

namespace miit::algebra
{
    Task2::Task2(Matrix<int>& matrix, const Generator& generator)
        : Exercise(matrix, generator)
    {
    }

    void Task2::solve()
    {
        if (matrix.getRows() == 0)
        {
            return;
        }

        // Идем справа налево: после удаления индексы слева не изменятся.
        for (std::size_t j = matrix.getCols(); j > 0; --j)
        {
            const std::size_t column = j - 1;
            if (matrix[0][column] % 2 == 0)
            {
                matrix.removeColumn(column);
            }
        }
    }
}
