#!/usr/bin/env python3
"""
Тестовый скрипт для проверки корректности реализации метода Гаусса-Жордана.
Сравнивает результаты с эталонными реализациями из NumPy.

Запуск:
    python test_gauss_jordan.py
"""

import numpy as np
import time
from gauss_jordan import GaussJordan


def test_solve_simple():
    """Тест решения простой системы 2x2"""
    print("=" * 60)
    print("Тест 1: Простая система 2x2")
    print("=" * 60)
    
    # Система: 2x + y = 5
    #          x + 3y = 5
    A = np.array([[2.0, 1.0],
                  [1.0, 3.0]])
    b = np.array([5.0, 5.0])
    
    # Наше решение
    x_ours = GaussJordan.solve_numpy(A, b)
    
    # Эталонное решение (NumPy)
    x_numpy = np.linalg.solve(A, b)
    
    print(f"Матрица A:\n{A}")
    print(f"Вектор b: {b}")
    print(f"Наше решение:  {x_ours}")
    print(f"NumPy решение: {x_numpy}")
    
    # Проверка
    if np.allclose(x_ours, x_numpy):
        print("✓ PASSED: Решения совпадают!")
    else:
        print("✗ FAILED: Решения НЕ совпадают!")
        return False
    
    # Проверка: A @ x = b
    residual = np.linalg.norm(A @ x_ours - b)
    print(f"Невязка ||Ax - b|| = {residual:.2e}")
    print()
    return True


def test_solve_3x3():
    """Тест решения системы 3x3"""
    print("=" * 60)
    print("Тест 2: Система 3x3")
    print("=" * 60)
    
    # Классическая тестовая система
    A = np.array([[2.0, 1.0, -1.0],
                  [-3.0, -1.0, 2.0],
                  [-2.0, 1.0, 2.0]])
    b = np.array([8.0, -11.0, -3.0])
    
    x_ours = GaussJordan.solve_numpy(A, b)
    x_numpy = np.linalg.solve(A, b)
    
    print(f"Наше решение:  {x_ours}")
    print(f"NumPy решение: {x_numpy}")
    print(f"Ожидаемое:     [2, 3, -1]")
    
    if np.allclose(x_ours, x_numpy):
        print("✓ PASSED: Решения совпадают!")
    else:
        print("✗ FAILED: Решения НЕ совпадают!")
        return False
    print()
    return True


def test_inverse():
    """Тест вычисления обратной матрицы"""
    print("=" * 60)
    print("Тест 3: Обратная матрица 3x3")
    print("=" * 60)
    
    A = np.array([[1.0, 2.0, 3.0],
                  [0.0, 1.0, 4.0],
                  [5.0, 6.0, 0.0]])
    
    # Наше решение
    A_inv_ours = GaussJordan.inverse_numpy(A)
    
    # Эталонное решение (NumPy)
    A_inv_numpy = np.linalg.inv(A)
    
    print(f"Исходная матрица A:\n{A}")
    print(f"\nНаша A^(-1):\n{A_inv_ours}")
    print(f"\nNumPy A^(-1):\n{A_inv_numpy}")
    
    if np.allclose(A_inv_ours, A_inv_numpy):
        print("✓ PASSED: Обратные матрицы совпадают!")
    else:
        print("✗ FAILED: Обратные матрицы НЕ совпадают!")
        return False
    
    # Проверка: A @ A^(-1) = I
    I_check = A @ A_inv_ours
    I_expected = np.eye(3)
    error = np.linalg.norm(I_check - I_expected)
    print(f"||A @ A^(-1) - I|| = {error:.2e}")
    print()
    return True


def test_random_large():
    """Тест на большой случайной матрице"""
    print("=" * 60)
    print("Тест 4: Случайная матрица 100x100")
    print("=" * 60)
    
    n = 100
    np.random.seed(42)  # Для воспроизводимости
    
    # Генерируем случайную невырожденную матрицу
    A = np.random.rand(n, n) + np.eye(n)  # +I для гарантии невырожденности
    b = np.random.rand(n)
    
    # Наше решение
    start = time.time()
    x_ours = GaussJordan.solve_numpy(A, b)
    time_ours = time.time() - start
    
    # NumPy решение
    start = time.time()
    x_numpy = np.linalg.solve(A, b)
    time_numpy = time.time() - start
    
    print(f"Размер матрицы: {n}x{n}")
    print(f"Время (наш метод): {time_ours:.4f} сек")
    print(f"Время (NumPy):     {time_numpy:.4f} сек")
    print(f"Отношение:         {time_ours/time_numpy:.1f}x")
    
    # Проверка точности
    max_diff = np.max(np.abs(x_ours - x_numpy))
    print(f"Макс. разница:     {max_diff:.2e}")
    
    if np.allclose(x_ours, x_numpy, rtol=1e-8):
        print("✓ PASSED: Решения совпадают!")
    else:
        print("✗ FAILED: Решения НЕ совпадают!")
        return False
    print()
    return True


def test_with_lists():
    """Тест работы с Python списками"""
    print("=" * 60)
    print("Тест 5: Работа с Python списками")
    print("=" * 60)
    
    A = [[4.0, 3.0], [6.0, 3.0]]
    b = [10.0, 12.0]
    
    x_ours = GaussJordan.solve(A, b)
    x_numpy = np.linalg.solve(np.array(A), np.array(b))
    
    print(f"Наше решение (list):  {x_ours}")
    print(f"NumPy решение:        {x_numpy.tolist()}")
    
    if np.allclose(x_ours, x_numpy):
        print("✓ PASSED: Решения совпадают!")
    else:
        print("✗ FAILED: Решения НЕ совпадают!")
        return False
    print()
    return True


def main():
    """Запуск всех тестов"""
    print("\n" + "=" * 60)
    print("  ТЕСТИРОВАНИЕ МЕТОДА ГАУССА-ЖОРДАНА")
    print("  Сравнение с numpy.linalg")
    print("=" * 60 + "\n")
    
    tests = [
        test_solve_simple,
        test_solve_3x3,
        test_inverse,
        test_random_large,
        test_with_lists,
    ]
    
    passed = 0
    failed = 0
    
    for test in tests:
        try:
            if test():
                passed += 1
            else:
                failed += 1
        except Exception as e:
            print(f"✗ EXCEPTION: {e}")
            failed += 1
    
    print("=" * 60)
    print(f"РЕЗУЛЬТАТЫ: {passed} passed, {failed} failed")
    print("=" * 60)
    
    if failed == 0:
        print("\n Все тесты пройдены успешно!")
        return 0
    else:
        print(f"\n {failed} тест(ов) провалено")
        return 1


if __name__ == "__main__":
    exit(main())


