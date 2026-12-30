#pragma once
#include "Generator.h"

namespace miit::algebra
{
    /** @brief Конкретный генератор нулей. */
    class ZeroGenerator : public Generator
    {
    public:
        /** @brief Создать генератор нулей. */
        ZeroGenerator();

        /** @brief Получить очередное число.
         *  @return Ноль.
         */
        int generate() const override;
    };
}
