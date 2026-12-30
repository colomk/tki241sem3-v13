#include "RandomGenerator.h"
#include <stdexcept>

miit::algebra::RandomGenerator::RandomGenerator(const int min, const int max)
    : engine(std::random_device{}())
{
    if (min > max)
    {
        throw std::invalid_argument("Нижняя граница больше верхней");
    }
    distribution = std::uniform_int_distribution<int>(min, max);
}

int miit::algebra::RandomGenerator::generate() const
{
    return distribution(engine);
}
