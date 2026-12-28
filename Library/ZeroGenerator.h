#pragma once
#include "ConstGenerator.h"

namespace miit::algebra
{
    /** @brief Генератор нулей. */
    class ZeroGenerator : public ConstGenerator
    {
    public:
        /** @brief Создать генератор со значением 0. */
        ZeroGenerator();
    };
}
