#pragma once
#include "Generator.h"
#include <cstddef>
#include <string>
#include <vector>

namespace miit::algebra
{
    /** @brief Шаблонный двумерный массив числового типа.
     *  @tparam T Тип элементов (поддерживающий std::to_string).
     */
    template<typename T>
    class Matrix
    {
    private:
        std::vector<std::vector<T>> data;
        std::size_t rows = 0;
        std::size_t columns = 0;

    public:
        /** @brief Создать пустую матрицу. */
        Matrix();

        /** @brief Создать матрицу заданного размера.
         *  @param rows Количество строк.
         *  @param cols Количество столбцов.
         */
        Matrix(const std::size_t rows, const std::size_t cols);

        /** @brief Конструктор копирования.
         *  @param other Исходная матрица.
         */
        Matrix(const Matrix& other);

        /** @brief Конструктор перемещения.
         *  @param other Перемещаемая матрица.
         */
        Matrix(Matrix&& other) noexcept;

        /** @brief Деструктор. */
        ~Matrix();

        /** @brief Копирующее присваивание.
         *  @param other Исходная матрица.
         *  @return Ссылка на текущую матрицу.
         */
        Matrix& operator=(const Matrix& other);

        /** @brief Перемещающее присваивание.
         *  @param other Перемещаемая матрица.
         *  @return Ссылка на текущую матрицу.
         */
        Matrix& operator=(Matrix&& other) noexcept;

        /** @brief Получить число строк.
         *  @return Количество строк.
         */
        std::size_t getRows() const;

        /** @brief Получить число столбцов.
         *  @return Количество столбцов.
         */
        std::size_t getCols() const;

        /** @brief Доступ к строке для чтения и записи элементов.
         *  @param row Индекс строки (начиная с нуля).
         *  @return Ссылка на строку. Не изменяйте ее размер напрямую.
         */
        std::vector<T>& operator[](const std::size_t row);

        /** @brief Доступ к строке константной матрицы.
         *  @param row Индекс строки.
         *  @return Константная ссылка на строку.
         */
        const std::vector<T>& operator[](const std::size_t row) const;

        /** @brief Сравнить размеры и элементы двух матриц.
         *  @param other Сравниваемая матрица.
         *  @return true, если матрицы совпадают.
         */
        bool operator==(const Matrix& other) const;

        /** @brief Заполнить элементы значениями генератора.
         *  @param generator Генератор чисел.
         */
        void fill(const Generator& generator);

        /** @brief Удалить столбец во всех строках.
         *  @param column Индекс удаляемого столбца.
         *  @throws std::out_of_range Если индекс неверный.
         */
        void removeColumn(const std::size_t column);

        /** @brief Представить содержимое в виде строки.
         *  @return Строки матрицы, разделенные переводом строки.
         */
        std::string toString() const;
    };
}

// Реализация шаблона должна быть доступна в каждом файле, где он используется.
#include "Matrix.cpp"
