# CMakeLists.txt для сборки Python модуля gauss_jordan
# Используется scikit-build-core для интеграции с pip/build

cmake_minimum_required(VERSION 3.15)

# Название проекта
project(gauss_jordan LANGUAGES CXX)

# Стандарт C++
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Оптимизация для Release сборки
set(CMAKE_CXX_FLAGS_RELEASE "-O3")

# Находим Python и pybind11
find_package(Python REQUIRED COMPONENTS Interpreter Development.Module)
find_package(pybind11 CONFIG REQUIRED)

# Создаём Python модуль
# pybind11_add_module автоматически:
# - добавляет правильные флаги компиляции
# - линкует с Python
# - устанавливает правильный суффикс (.cpython-310-x86_64-linux-gnu.so)
pybind11_add_module(gauss_jordan_core
    # Исходные файлы
    src/GaussJordan.cpp
    python/bindings.cpp
)

# Добавляем директорию с заголовками
target_include_directories(gauss_jordan_core PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# Устанавливаем модуль в правильное место
# scikit-build-core использует эту директиву для размещения .so файла
# DESTINATION . означает корень wheel.install-dir (т.е. gauss_jordan/)
install(TARGETS gauss_jordan_core
    LIBRARY DESTINATION .
)

