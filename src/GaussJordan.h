#pragma once

#include <vector>
#include <pybind11/numpy.h>

namespace py = pybind11;

/**
 * Класс GaussJordan реализует метод Гаусса-Жордана для:
 * 1. Решения систем линейных уравнений Ax = b
 * 2. Нахождения обратной матрицы A^(-1)
 */
class GaussJordan {
public:
    /**
     * Решает систему линейных уравнений Ax = b методом Гаусса-Жордана
     * @param A - матрица коэффициентов (n x n)
     * @param b - вектор правой части (n)
     * @return x - вектор решений (n)
     * @throws runtime_error если матрица вырожденная
     */
    static std::vector<double> solve(
        const std::vector<std::vector<double>>& A,
        const std::vector<double>& b
    );

    /**
     * Решает систему линейных уравнений, принимая numpy массивы
     * @param A - матрица коэффициентов (numpy 2D array)
     * @param b - вектор правой части (numpy 1D array)
     * @return x - вектор решений (numpy 1D array)
     */
    static py::array_t<double> solveNDArray(
        py::array_t<double> A,
        py::array_t<double> b
    );

    /**
     * Вычисляет обратную матрицу методом Гаусса-Жордана
     * @param A - исходная матрица (n x n)
     * @return A^(-1) - обратная матрица (n x n)
     * @throws runtime_error если матрица вырожденная
     */
    static std::vector<std::vector<double>> inverse(
        const std::vector<std::vector<double>>& A
    );

    /**
     * Вычисляет обратную матрицу, принимая numpy массив
     * @param A - исходная матрица (numpy 2D array)
     * @return A^(-1) - обратная матрица (numpy 2D array)
     */
    static py::array_t<double> inverseNDArray(
        py::array_t<double> A
    );

private:
    static constexpr double EPS = 1e-10;  // Порог для определения вырожденности
};


