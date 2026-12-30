#include "IStreamGenerator.h"
#include <stdexcept>

miit::algebra::IStreamGenerator::IStreamGenerator(std::istream& input)
    : input(input)
{
}

int miit::algebra::IStreamGenerator::generate() const
{
    int value = 0;
    if (!(input >> value))
    {
        throw std::runtime_error("Не удалось прочитать целое число");
    }
    return value;
}
