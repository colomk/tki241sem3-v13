#pragma once
#include "Generator.h"
#include <istream>

namespace miit::algebra
{
    /** @brief Адаптер входного потока для генератора. Не входит в Library. */
    class IStreamGenerator : public Generator
    {
    private:
        std::istream& input;

    public:
        /** @brief Подключить источник чисел.
         *  @param input Входной поток.
         */
        explicit IStreamGenerator(std::istream& input);

        /** @brief Считать очередное целое число.
         *  @return Считанное число.
         *  @throws std::runtime_error При ошибке ввода.
         */
        int generate() const override;
    };
}
