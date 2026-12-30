#include "MatrixIO.h"
#include "IStreamGenerator.h"
#include "RandomGenerator.h"
#include "ConstGenerator.h"
#include "ZeroGenerator.h"
#include "Task1.h"
#include "Task2.h"
#include <iostream>
#include <exception>
#include <stdexcept>
#include <utility>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace miit::algebra;

/** @brief Варианты заполнения матрицы. */
enum class FillMode
{
    Random = 1,
    Keyboard = 2,
    Zeros = 3,
    Constant = 4
};

/** @brief Коды завершения программы. */
enum class ExitCode { Success = 0, Error = 1 };

/** @brief Напечатать меню заполнения. */
void printMenu();

/** @brief Вывести размеры и содержимое матрицы.
 *  @param title Подпись матрицы.
 *  @param matrix Матрица для вывода.
 */
void printMatrix(const std::string& title, const Matrix<int>& matrix);

/** @brief Продемонстрировать решение двух заданий.
 *  @param rows Количество строк.
 *  @param cols Количество столбцов.
 *  @param generator Способ заполнения.
 */
void runExercises(const std::size_t rows, const std::size_t cols, const Generator& generator);

/** @brief Точка входа: выбор размера и генератора.
 *  @return Код завершения программы.
 */
int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    try
    {
        int n = 0;
        int m = 0;
        std::cout << "Вариант 13\nВведите число строк и столбцов: ";
        if (!(std::cin >> n >> m) || n <= 0 || m <= 0)
        {
            throw std::invalid_argument("Размеры должны быть положительными целыми числами");
        }
        const auto rows = static_cast<std::size_t>(n);
        const auto cols = static_cast<std::size_t>(m);

        printMenu();
        int choice = 0;
        if (!(std::cin >> choice))
        {
            throw std::invalid_argument("Неверный пункт меню");
        }

        switch (static_cast<FillMode>(choice))
        {
            case FillMode::Random:
            {
                int min = 0;
                int max = 0;
                std::cout << "Введите нижнюю и верхнюю границы: ";
                if (!(std::cin >> min >> max))
                {
                    throw std::invalid_argument("Неверные границы");
                }
                const RandomGenerator generator(min, max);
                runExercises(rows, cols, generator);
                break;
            }
            case FillMode::Keyboard:
            {
                std::cout << "Вводите числа по строкам. Для каждого задания — отдельная матрица.\n";
                const IStreamGenerator generator(std::cin);
                runExercises(rows, cols, generator);
                break;
            }
            case FillMode::Zeros:
            {
                const ZeroGenerator generator;
                runExercises(rows, cols, generator);
                break;
            }
            case FillMode::Constant:
            {
                int value = 0;
                std::cout << "Введите постоянное число: ";
                if (!(std::cin >> value))
                {
                    throw std::invalid_argument("Неверное число");
                }
                const ConstGenerator generator(value);
                runExercises(rows, cols, generator);
                break;
            }
            default:
                throw std::invalid_argument("Такого пункта меню нет");
        }
    }
    catch (const std::exception& error)
    {
        std::cerr << "Ошибка: " << error.what() << '\n';
        return static_cast<int>(ExitCode::Error);
    }
    return static_cast<int>(ExitCode::Success);
}

void printMenu()
{
    std::cout
        << static_cast<int>(FillMode::Random) << " — случайные числа\n"
        << static_cast<int>(FillMode::Keyboard) << " — ввод с клавиатуры\n"
        << static_cast<int>(FillMode::Zeros) << " — нули\n"
        << static_cast<int>(FillMode::Constant) << " — постоянное значение\n"
        << "Ваш выбор: ";
}

void printMatrix(const std::string& title, const Matrix<int>& matrix)
{
    std::cout << title << " (" << matrix.getRows() << " x " << matrix.getCols() << ")\n";
    if (matrix.getRows() == 0 || matrix.getCols() == 0)
    {
        std::cout << "(пустая матрица)\n";
    }
    else
    {
        std::cout << matrix;
    }
}

void runExercises(const std::size_t rows, const std::size_t cols, const Generator& generator)
{
    Matrix<int> first(rows, cols);
    std::cout << "\nЗадание 1. Заполнение матрицы\n";
    Task1 task1(first, generator);
    printMatrix("Исходная матрица", first);
    task1.solve();
    printMatrix("Четные элементы заменены максимумами по модулю столбцов", first);

    Matrix<int> second(rows, cols);
    std::cout << "\nЗадание 2. Заполнение матрицы\n";
    Task2 task2(second, generator);
    printMatrix("Исходная матрица", second);
    task2.solve();
    printMatrix("Удалены столбцы с четным первым элементом", second);

    const Matrix<int> copy(second);
    Matrix<int> assigned;
    assigned = copy;
    printMatrix("Копия результата", assigned);
}
