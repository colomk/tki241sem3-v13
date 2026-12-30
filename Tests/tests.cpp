#include "MatrixIO.h"
#include "IStreamGenerator.h"
#include "RandomGenerator.h"
#include "ZeroGenerator.h"
#include "ConstGenerator.h"
#include "Task1.h"
#include "Task2.h"
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <initializer_list>
#include <limits>
#include <utility>
#include <type_traits>

using namespace miit::algebra;

namespace
{
    std::size_t passed = 0;
    std::size_t failed = 0;
}

/** @brief Проверить условие теста и записать результат. */
void check(const bool condition, const char* const name);

/** @brief Построить матрицу для сравнения в тестах. */
Matrix<int> makeMatrix(const std::initializer_list<std::initializer_list<int>> rows);

/** @brief Проверить конструкторы, операторы и изменение размера. */
void testMatrix();

/** @brief Проверить все способы заполнения. */
void testGenerators();

/** @brief Проверить первый пункт варианта 13. */
void testTask1();

/** @brief Проверить второй пункт варианта 13. */
void testTask2();

/** @brief Запустить модульные тесты и вернуть код результата. */
int main()
{
    testMatrix();
    testGenerators();
    testTask1();
    testTask2();
    std::cout << "Passed: " << passed << " / " << passed + failed << '\n';
    return failed == 0 ? 0 : 1;
}

void check(const bool condition, const char* const name)
{
    if (condition)
    {
        ++passed;
        std::cout << "[OK] " << name << '\n';
    }
    else
    {
        ++failed;
        std::cout << "[FAIL] " << name << '\n';
    }
}

Matrix<int> makeMatrix(const std::initializer_list<std::initializer_list<int>> rows)
{
    const std::size_t cols = rows.size() == 0 ? 0 : rows.begin()->size();
    Matrix<int> matrix(rows.size(), cols);
    std::size_t i = 0;
    for (const auto& row : rows)
    {
        if (row.size() != cols)
        {
            throw std::invalid_argument("Invalid test matrix");
        }
        std::size_t j = 0;
        for (const auto value : row)
        {
            matrix[i][j++] = value;
        }
        ++i;
    }
    return matrix;
}

void testMatrix()
{
    Matrix<int> empty;
    check(empty == Matrix<int>(0, 0), "Default constructor");
    Matrix<int> matrix(2, 3);
    check(matrix == makeMatrix({{0, 0, 0}, {0, 0, 0}}), "Sized constructor");

    matrix[0][1] = 7;
    Matrix<int> copy(matrix);
    copy[0][1] = -5;
    check(matrix[0][1] == 7 && copy[0][1] == -5, "Independent copy constructor");
    Matrix<int> assigned;
    assigned = matrix;
    check(assigned == matrix, "Copy assignment");

    Matrix<int> moved(std::move(copy));
    check(moved == makeMatrix({{0, -5, 0}, {0, 0, 0}})
        && copy == empty, "Move constructor");
    Matrix<int> movedAgain;
    movedAgain = std::move(moved);
    check(movedAgain == makeMatrix({{0, -5, 0}, {0, 0, 0}})
        && moved == empty, "Move assignment");

    const Matrix<int>& constant = matrix;
    check(constant[0][1] == 7, "Const operator[]");

    bool thrown = false;
    try { matrix[5][0] = 1; }
    catch (const std::out_of_range&) { thrown = true; }
    check(thrown, "Out-of-range row");

    Matrix<int> io = makeMatrix({{1, 2}, {3, 4}});
    check(io.toString() == "1\t2\n3\t4\n", "toString");
    std::ostringstream out;
    out << io;
    check(out.str() == io.toString(), "operator<<");
    std::istringstream input("5 6 7 8");
    input >> io;
    check(io == makeMatrix({{5, 6}, {7, 8}}), "operator>>");

    io.removeColumn(0);
    check(io == makeMatrix({{6}, {8}}), "removeColumn");
    io.removeColumn(0);
    check(io == Matrix<int>(2, 0), "Remove last column");
    thrown = false;
    try { io.removeColumn(0); }
    catch (const std::out_of_range&) { thrown = true; }
    check(thrown, "Invalid column index");
    check(!(Matrix<int>(0, 3) == Matrix<int>(0, 2)), "Empty matrices with different dimensions");

    Matrix<double> fractional(1, 1);
    fractional[0][0] = 2.5;
    check(fractional[0][0] == 2.5 && fractional.toString() == "2.500000\n",
        "Matrix<double> template");
}

void testGenerators()
{
    check(std::is_abstract<Generator>::value, "Generator is abstract");
    check(std::is_abstract<Exercise>::value, "Exercise is abstract");
    check(!std::is_abstract<ZeroGenerator>::value, "ZeroGenerator is concrete");
    Matrix<int> matrix(2, 2);
    const ConstGenerator constant(4);
    matrix.fill(constant);
    check(matrix == makeMatrix({{4, 4}, {4, 4}}), "Constant generator");

    const ZeroGenerator zero;
    matrix.fill(zero);
    check(matrix == Matrix<int>(2, 2), "Zero generator");

    constexpr int min = -5;
    constexpr int max = 5;
    const RandomGenerator random(min, max);
    matrix.fill(random);
    bool inRange = true;
    for (std::size_t i = 0; i < matrix.getRows(); ++i)
    {
        for (std::size_t j = 0; j < matrix.getCols(); ++j)
        {
            inRange = inRange && matrix[i][j] >= min && matrix[i][j] <= max;
        }
    }
    check(inRange, "Random generator range");
    const RandomGenerator fixed(3, 3);
    matrix.fill(fixed);
    check(matrix == makeMatrix({{3, 3}, {3, 3}}), "Random generator equal bounds");

    bool thrown = false;
    try { RandomGenerator invalid(max, min); }
    catch (const std::invalid_argument&) { thrown = true; }
    check(thrown, "Invalid random range");

    std::istringstream input("1 2 -3 4");
    const IStreamGenerator stream(input);
    matrix.fill(stream);
    check(matrix == makeMatrix({{1, 2}, {-3, 4}}), "Stream generator");
    thrown = false;
    try { stream.generate(); }
    catch (const std::runtime_error&) { thrown = true; }
    check(thrown, "Stream input failure");
}

void testTask1()
{
    Matrix<int> matrix(3, 3);
    std::istringstream input("2 -4 0 -7 5 -9 4 -8 6");
    const IStreamGenerator generator(input);
    Task1 task(matrix, generator);
    check(matrix == makeMatrix({{2, -4, 0}, {-7, 5, -9}, {4, -8, 6}}),
        "Exercise constructor fills matrix");
    Exercise& exercise = task;
    exercise.solve();
    check(matrix == makeMatrix({{-7, -8, -9}, {-7, 5, -9}, {-7, -8, -9}}),
        "Task1: independent column maxima, negative values and zero");

    Matrix<int> tie(3, 1);
    std::istringstream tieInput("-8 8 2");
    const IStreamGenerator tieGenerator(tieInput);
    Task1 tieTask(tie, tieGenerator);
    tieTask.solve();
    check(tie == makeMatrix({{-8}, {-8}, {-8}}), "Task1: first maximum on tie");

    Matrix<int> odd(2, 2);
    std::istringstream oddInput("1 -3 7 5");
    const IStreamGenerator oddGenerator(oddInput);
    Task1 oddTask(odd, oddGenerator);
    oddTask.solve();
    check(odd == makeMatrix({{1, -3}, {7, 5}}), "Task1: no even numbers");

    const ZeroGenerator zero;
    Matrix<int> zeros(2, 2);
    Task1 zeroTask(zeros, zero);
    zeroTask.solve();
    check(zeros == Matrix<int>(2, 2), "Task1: all zeros");

    const int minimum = std::numeric_limits<int>::min();
    Matrix<int> extreme(2, 1);
    std::istringstream extremeInput(std::to_string(minimum) + " 2");
    const IStreamGenerator extremeGenerator(extremeInput);
    Task1 extremeTask(extreme, extremeGenerator);
    extremeTask.solve();
    check(extreme == makeMatrix({{minimum}, {minimum}}), "Task1: INT_MIN modulus");

    Matrix<int> empty(0, 3);
    Task1 emptyTask(empty, zero);
    emptyTask.solve();
    check(empty == Matrix<int>(0, 3), "Task1: no rows");
}

void testTask2()
{
    Matrix<int> matrix(2, 5);
    std::istringstream input("2 0 -3 4 5 10 11 12 13 14");
    const IStreamGenerator generator(input);
    Task2 task(matrix, generator);
    task.solve();
    check(matrix == makeMatrix({{-3, 5}, {12, 14}}),
        "Task2: adjacent, zero and even first elements");

    Matrix<int> all(2, 3);
    const ConstGenerator even(-2);
    Task2 allTask(all, even);
    allTask.solve();
    check(all == Matrix<int>(2, 0), "Task2: all columns removed");

    Matrix<int> none(2, 2);
    const ConstGenerator odd(3);
    Task2 noneTask(none, odd);
    noneTask.solve();
    check(none == makeMatrix({{3, 3}, {3, 3}}), "Task2: no columns removed");

    Matrix<int> single(1, 1);
    const ZeroGenerator zero;
    Task2 singleTask(single, zero);
    singleTask.solve();
    check(single == Matrix<int>(1, 0), "Task2: single column");

    Matrix<int> empty(0, 3);
    Task2 emptyTask(empty, zero);
    emptyTask.solve();
    check(empty == Matrix<int>(0, 3), "Task2: no rows");
}
