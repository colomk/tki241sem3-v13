#pragma once
#include "Generator.h"

namespace miit::algebra
{
    /** @brief Генератор одного постоянного значения. */
    class ConstGenerator : public Generator
    {
    private:
        int value;

    public:
        /** @brief Создать генератор.
         *  @param value Значение для заполнения.
         */
        explicit ConstGenerator(const int value);

        /** @brief Получить постоянное значение.
         *  @return Значение, переданное конструктору.
         */
        int generate() const override;
    };
}
