# Gauss-Jordan Elimination

Python пакет с C++ реализацией метода Гаусса-Жордана для:
- Решения систем линейных уравнений (СЛАУ): `Ax = b`
- Вычисления обратной матрицы: `A⁻¹`

## Быстрый старт (Docker)

### 1. Сборка Docker образа

```bash
cd gauss_jordan
docker build -t gauss_jordan .
```

### 2. Запуск тестов в контейнере

```bash
docker run --rm gauss_jordan
```


### 3. Извлечение собранного .whl файла

**Linux/macOS:**
```bash
mkdir -p dist_out
docker run --rm -v $(pwd)/dist_out:/out gauss_jordan sh -c "cp /app/dist/*.whl /out/"
ls dist_out/
```

**Windows PowerShell:**
```powershell
mkdir dist_out -Force
docker run --rm -v "${PWD}/dist_out:/out" gauss_jordan sh -c "cp /app/dist/*.whl /out/"
dir dist_out
```

**Windows CMD:**
```cmd
mkdir dist_out
docker run --rm -v "%cd%/dist_out:/out" gauss_jordan sh -c "cp /app/dist/*.whl /out/"
dir dist_out
```

### 4. Установка пакета из .whl

```bash
pip install dist_out/gauss_jordan-0.1.0-*.whl
```

Или в docker-контейнере

```bash
docker run --rm -v "${PWD}:/whl" python:3.10-slim sh -c "pip install /whl/gauss_jordan-0.1.0-cp310-cp310-linux_x86_64.whl && python -c 'from gauss_jordan import GaussJordan; print(GaussJordan.solve([[2,1],[1,3]], [5,5]))'"

```
---

## Использование

```python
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
```

---

## API

### `GaussJordan.solve(A, b)` / `GaussJordan.solve_numpy(A, b)`

Решает систему линейных уравнений Ax = b методом Гаусса-Жордана.

| Параметр | Тип | Описание |
|----------|-----|----------|
| `A` | list[list] или numpy.ndarray | Квадратная матрица коэффициентов (n × n) |
| `b` | list или numpy.ndarray | Вектор правой части (n) |

**Возвращает:** вектор решений x (n)

**Исключения:** `RuntimeError` если матрица вырожденная

### `GaussJordan.inverse(A)` / `GaussJordan.inverse_numpy(A)`

Вычисляет обратную матрицу A⁻¹ методом Гаусса-Жордана.

| Параметр | Тип | Описание |
|----------|-----|----------|
| `A` | list[list] или numpy.ndarray | Квадратная матрица (n × n) |

**Возвращает:** обратная матрица A⁻¹ (n × n)

**Исключения:** `RuntimeError` если матрица вырожденная

---

## Сборка из исходников (без Docker)

### Требования

- Python >= 3.10
- C++ компилятор (g++)
- CMake >= 3.15
- pybind11

### Установка зависимостей

**Ubuntu/Debian:**
```bash
sudo apt-get update
sudo apt-get install -y g++ cmake python3-dev
pip install build pybind11 scikit-build-core numpy
```

### Сборка wheel

```bash
python -m build --wheel
pip install dist/*.whl
```

### Сборка через Makefile (для разработки)

```bash
pip install pybind11
make
# Модуль будет в python/gauss_jordan_core.*.so
```

---

## Структура проекта

```
gauss_jordan/
├── src/
│   ├── GaussJordan.h         # Заголовочный файл C++
│   └── GaussJordan.cpp       # Реализация алгоритма
├── python/
│   └── bindings.cpp          # pybind11 биндинги
├── gauss_jordan/
│   └── __init__.py           # Python пакет
├── CMakeLists.txt            # Конфигурация CMake
├── Makefile                  # Альтернативная сборка
├── pyproject.toml            # Конфигурация пакета
├── Dockerfile                # Сборка в python:3.10-slim
├── test_gauss_jordan.py      # Тесты
└── README.md
```

---

## Алгоритм

**Метод Гаусса-Жордана** — модификация метода Гаусса, которая приводит расширенную матрицу `[A|b]` к приведённому ступенчатому виду `[I|x]`.

### Особенности реализации:
- Частичный выбор главного элемента (pivoting) для численной устойчивости
- Проверка на вырожденность матрицы
- Сложность: O(n³)

### Сравнение с NumPy

| Матрица | Наш метод | NumPy | Отношение |
|---------|-----------|-------|-----------|
| 100×100 | ~0.05 сек | ~0.001 сек | ~50x |

NumPy использует оптимизированные LAPACK библиотеки, поэтому работает быстрее. Наша реализация — учебная, демонстрирующая принцип работы алгоритма.

---

## Лицензия

MIT
