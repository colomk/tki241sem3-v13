#pragma once

namespace miit::algebra
{
    /** @brief Абстрактный интерфейс генерации целых чисел. */
    class Generator
    {
    public:
        /** @brief Виртуальный деструктор. */
        virtual ~Generator() = default;

        /** @brief Получить очередное число.
         *  @return Целое число.
         */
        virtual int generate() const = 0;
    };
}
