#pragma once
#include "Generator.h"
#include <random>

namespace miit::algebra
{
    /** @brief Генератор случайных чисел в заданном интервале. */
    class RandomGenerator : public Generator
    {
    private:
        mutable std::mt19937 engine;
        mutable std::uniform_int_distribution<int> distribution;

    public:
        /** @brief Создать генератор с заданными границами.
         *  @param min Нижняя граница включительно.
         *  @param max Верхняя граница включительно.
         *  @throws std::invalid_argument Если min > max.
         */
        RandomGenerator(const int min, const int max);

        /** @brief Получить случайное число.
         *  @return Число из заданного интервала.
         */
        int generate() const override;
    };
}
