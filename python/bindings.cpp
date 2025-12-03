/**
 * Python биндинги для класса GaussJordan
 * Использует pybind11 для создания интерфейса между C++ и Python
 */

#include "../src/GaussJordan.h"
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/numpy.h>

namespace py = pybind11;

// Макрос PYBIND11_MODULE создаёт точку входа для Python модуля
// Первый аргумент - имя модуля (будет импортироваться как `import gauss_jordan_core`)
// Второй аргумент - переменная для определения модуля
PYBIND11_MODULE(gauss_jordan_core, m) {
    m.doc() = R"doc(
        Gauss-Jordan Elimination Method
        ================================
        
        This module provides C++ implementations of the Gauss-Jordan elimination
        algorithm for solving linear systems and computing matrix inverses.
        
        Functions are available both for Python lists and NumPy arrays.
    )doc";

    // Регистрируем класс GaussJordan в Python
    py::class_<GaussJordan>(m, "GaussJordan")
        // Методы для работы с Python списками (std::vector)
        .def_static("solve", &GaussJordan::solve,
            R"doc(
                Solve linear system Ax = b using Gauss-Jordan elimination.
                
                Args:
                    A: Coefficient matrix (n x n) as list of lists
                    b: Right-hand side vector (n) as list
                    
                Returns:
                    Solution vector x (n) as list
                    
                Raises:
                    RuntimeError: If matrix is singular
            )doc",
            py::arg("A"), py::arg("b"))
        
        .def_static("inverse", &GaussJordan::inverse,
            R"doc(
                Compute matrix inverse using Gauss-Jordan elimination.
                
                Args:
                    A: Square matrix (n x n) as list of lists
                    
                Returns:
                    Inverse matrix A^(-1) (n x n) as list of lists
                    
                Raises:
                    RuntimeError: If matrix is singular
            )doc",
            py::arg("A"))
        
        // Методы для работы с NumPy массивами (более эффективные)
        .def_static("solve_numpy", &GaussJordan::solveNDArray,
            R"doc(
                Solve linear system Ax = b using Gauss-Jordan elimination.
                Optimized version accepting NumPy arrays.
                
                Args:
                    A: Coefficient matrix (n x n) as numpy.ndarray
                    b: Right-hand side vector (n) as numpy.ndarray
                    
                Returns:
                    Solution vector x (n) as numpy.ndarray
                    
                Raises:
                    RuntimeError: If matrix is singular
            )doc",
            py::arg("A"), py::arg("b"))
        
        .def_static("inverse_numpy", &GaussJordan::inverseNDArray,
            R"doc(
                Compute matrix inverse using Gauss-Jordan elimination.
                Optimized version accepting NumPy arrays.
                
                Args:
                    A: Square matrix (n x n) as numpy.ndarray
                    
                Returns:
                    Inverse matrix A^(-1) (n x n) as numpy.ndarray
                    
                Raises:
                    RuntimeError: If matrix is singular
            )doc",
            py::arg("A"));
}

