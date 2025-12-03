#include "GaussJordan.h"
#include <cmath>
#include <stdexcept>
#include <algorithm>


std::vector<double> GaussJordan::solve(
    const std::vector<std::vector<double>>& A,
    const std::vector<double>& b
) {
    size_t n = A.size();
    
    if (n == 0) {
        throw std::runtime_error("Matrix A is empty");
    }
    if (A[0].size() != n) {
        throw std::runtime_error("Matrix A must be square");
    }
    if (b.size() != n) {
        throw std::runtime_error("Vector b size must match matrix dimension");
    }

    // Создаём расширенную матрицу [A|b]
    std::vector<std::vector<double>> aug(n, std::vector<double>(n + 1));
    for (size_t i = 0; i < n; ++i) {
        for (size_t j = 0; j < n; ++j) {
            aug[i][j] = A[i][j];
        }
        aug[i][n] = b[i];
    }

    for (size_t col = 0; col < n; ++col) {

        size_t maxRow = col;
        double maxVal = std::abs(aug[col][col]);
        for (size_t row = col + 1; row < n; ++row) {
            if (std::abs(aug[row][col]) > maxVal) {
                maxVal = std::abs(aug[row][col]);
                maxRow = row;
            }
        }

        if (maxVal < EPS) {
            throw std::runtime_error("Matrix is singular (degenerate), no unique solution exists");
        }

        if (maxRow != col) {
            std::swap(aug[col], aug[maxRow]);
        }

        double pivot = aug[col][col];
        for (size_t j = col; j <= n; ++j) {
            aug[col][j] /= pivot;
        }

        for (size_t row = 0; row < n; ++row) {
            if (row != col) {
                double factor = aug[row][col];
                for (size_t j = col; j <= n; ++j) {
                    aug[row][j] -= factor * aug[col][j];
                }
            }
        }
    }

    std::vector<double> x(n);
    for (size_t i = 0; i < n; ++i) {
        x[i] = aug[i][n];
    }

    return x;
}

py::array_t<double> GaussJordan::solveNDArray(
    py::array_t<double> A,
    py::array_t<double> b
) {
    py::buffer_info buf_A = A.request();
    py::buffer_info buf_b = b.request();

    if (buf_A.ndim != 2) {
        throw std::runtime_error("Matrix A must be 2-dimensional");
    }
    if (buf_b.ndim != 1) {
        throw std::runtime_error("Vector b must be 1-dimensional");
    }

    ssize_t n = buf_A.shape[0];
    ssize_t m = buf_A.shape[1];

    if (n != m) {
        throw std::runtime_error("Matrix A must be square");
    }
    if (buf_b.shape[0] != n) {
        throw std::runtime_error("Vector b size must match matrix dimension");
    }

    auto* ptr_A = static_cast<double*>(buf_A.ptr);
    auto* ptr_b = static_cast<double*>(buf_b.ptr);

    std::vector<std::vector<double>> A_vec(n, std::vector<double>(n));
    std::vector<double> b_vec(n);

    for (ssize_t i = 0; i < n; ++i) {
        for (ssize_t j = 0; j < n; ++j) {
            A_vec[i][j] = ptr_A[i * n + j];
        }
        b_vec[i] = ptr_b[i];
    }

    std::vector<double> x = solve(A_vec, b_vec);

    auto result = py::array_t<double>(n);
    py::buffer_info buf_result = result.request();
    auto* ptr_result = static_cast<double*>(buf_result.ptr);

    for (ssize_t i = 0; i < n; ++i) {
        ptr_result[i] = x[i];
    }

    return result;
}

std::vector<std::vector<double>> GaussJordan::inverse(
    const std::vector<std::vector<double>>& A
) {
    size_t n = A.size();

    if (n == 0) {
        throw std::runtime_error("Matrix A is empty");
    }
    if (A[0].size() != n) {
        throw std::runtime_error("Matrix A must be square");
    }

    std::vector<std::vector<double>> aug(n, std::vector<double>(2 * n));
    for (size_t i = 0; i < n; ++i) {
        for (size_t j = 0; j < n; ++j) {
            aug[i][j] = A[i][j];
            aug[i][j + n] = (i == j) ? 1.0 : 0.0;
        }
    }

    for (size_t col = 0; col < n; ++col) {

        size_t maxRow = col;
        double maxVal = std::abs(aug[col][col]);
        for (size_t row = col + 1; row < n; ++row) {
            if (std::abs(aug[row][col]) > maxVal) {
                maxVal = std::abs(aug[row][col]);
                maxRow = row;
            }
        }

        if (maxVal < EPS) {
            throw std::runtime_error("Matrix is singular, inverse does not exist");
        }

        if (maxRow != col) {
            std::swap(aug[col], aug[maxRow]);
        }

        double pivot = aug[col][col];
        for (size_t j = 0; j < 2 * n; ++j) {
            aug[col][j] /= pivot;
        }

        for (size_t row = 0; row < n; ++row) {
            if (row != col) {
                double factor = aug[row][col];
                for (size_t j = 0; j < 2 * n; ++j) {
                    aug[row][j] -= factor * aug[col][j];
                }
            }
        }
    }

    std::vector<std::vector<double>> inv(n, std::vector<double>(n));
    for (size_t i = 0; i < n; ++i) {
        for (size_t j = 0; j < n; ++j) {
            inv[i][j] = aug[i][j + n];
        }
    }

    return inv;
}

py::array_t<double> GaussJordan::inverseNDArray(
    py::array_t<double> A
) {
    py::buffer_info buf_A = A.request();

    if (buf_A.ndim != 2) {
        throw std::runtime_error("Matrix A must be 2-dimensional");
    }

    ssize_t n = buf_A.shape[0];
    ssize_t m = buf_A.shape[1];

    if (n != m) {
        throw std::runtime_error("Matrix A must be square");
    }

    auto* ptr_A = static_cast<double*>(buf_A.ptr);

    std::vector<std::vector<double>> A_vec(n, std::vector<double>(n));
    for (ssize_t i = 0; i < n; ++i) {
        for (ssize_t j = 0; j < n; ++j) {
            A_vec[i][j] = ptr_A[i * n + j];
        }
    }

    std::vector<std::vector<double>> inv = inverse(A_vec);

    auto result = py::array_t<double>({n, n});
    py::buffer_info buf_result = result.request();
    auto* ptr_result = static_cast<double*>(buf_result.ptr);

    for (ssize_t i = 0; i < n; ++i) {
        for (ssize_t j = 0; j < n; ++j) {
            ptr_result[i * n + j] = inv[i][j];
        }
    }

    return result;
}

