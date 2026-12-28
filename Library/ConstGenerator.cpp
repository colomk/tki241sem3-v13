#include "ConstGenerator.h"

miit::algebra::ConstGenerator::ConstGenerator(int value)
    : value(value)
{
}

int miit::algebra::ConstGenerator::generate() const
{
    return value;
}
