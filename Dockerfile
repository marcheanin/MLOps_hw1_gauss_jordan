# Dockerfile для сборки Python пакета gauss_jordan
# Базовый образ: python:3.10-slim

FROM python:3.10-slim

# Метаданные
LABEL maintainer="student@example.com"
LABEL description="Build environment for gauss_jordan package"

# Рабочая директория
WORKDIR /app

# Установка зависимостей для сборки C++ кода
# - g++: компилятор C++
# - cmake: система сборки
# - make: утилита сборки
RUN apt-get update && apt-get install -y --no-install-recommends \
    g++ \
    cmake \
    make \
    && rm -rf /var/lib/apt/lists/*

# Установка Python зависимостей для сборки
RUN pip install --no-cache-dir \
    build \
    pybind11 \
    scikit-build-core \
    numpy

# Копируем исходники проекта
COPY . .

# Собираем wheel
RUN python -m build --wheel

# Устанавливаем собранный пакет для проверки
RUN pip install dist/*.whl

# Копируем тестовый скрипт в отдельную директорию
# (чтобы локальная папка gauss_jordan/ не перекрывала установленный пакет)
RUN mkdir /tests && cp test_gauss_jordan.py /tests/

# Рабочая директория для тестов
WORKDIR /tests

# Команда по умолчанию - запуск тестов
CMD ["python", "test_gauss_jordan.py"]

