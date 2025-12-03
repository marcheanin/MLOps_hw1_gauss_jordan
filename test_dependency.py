import numpy as np
from gauss_jordan import GaussJordan

# Решение СЛАУ Ax = b
A = np.array([[2.0, 1.0, -1.0],
              [-3.0, -1.0, 2.0],
              [-2.0, 1.0, 2.0]])
b = np.array([8.0, -11.0, -3.0])

x = GaussJordan.solve_numpy(A, b)
print(f"Решение: {x}")  # [2, 3, -1]

# Вычисление обратной матрицы
A_inv = GaussJordan.inverse_numpy(A)
print(f"A^(-1):\n{A_inv}")

# Проверка: A @ A^(-1) = I
print(f"A @ A^(-1) =\n{A @ A_inv}")