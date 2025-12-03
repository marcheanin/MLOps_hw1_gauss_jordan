# Makefile для сборки Python биндингов метода Гаусса-Жордана
# Основан на примере из материалов курса MLOps

# Компилятор
CXX = g++

# Флаги компиляции:
# -std=c++11   : стандарт C++11
# -O3          : максимальная оптимизация
# -Wall        : все предупреждения
# -fPIC        : Position Independent Code (нужно для shared library)
# $(shell ...) : получаем флаги от pybind11 и python
CXXFLAGS = -std=c++11 -O3 -Wall -fPIC \
           -I$(SRC_DIR) \
           $(shell python3 -m pybind11 --includes)

# Флаги линковки для создания shared library
PY_LDFLAGS = $(shell python3-config --ldflags) -shared -fPIC

# Директории
SRC_DIR = src
PYTHON_DIR = python

# Имя выходного модуля (с правильным суффиксом для текущей версии Python)
# python3-config --extension-suffix возвращает что-то вроде .cpython-310-x86_64-linux-gnu.so
MODULE_NAME = gauss_jordan_core
MODULE_SUFFIX = $(shell python3-config --extension-suffix)
MODULE_OUTPUT = $(PYTHON_DIR)/$(MODULE_NAME)$(MODULE_SUFFIX)

# Объектные файлы
OBJS = $(PYTHON_DIR)/bindings.o $(SRC_DIR)/GaussJordan.o

# ============== TARGETS ==============

# Цель по умолчанию
all: module

# Сборка Python модуля
module: $(OBJS)
	$(CXX) $(OBJS) -o $(MODULE_OUTPUT) $(PY_LDFLAGS) $(CXXFLAGS)
	@echo ""
	@echo "✓ Module built successfully: $(MODULE_OUTPUT)"
	@echo "  You can now import it in Python:"
	@echo "  >>> from gauss_jordan.python import gauss_jordan_core"

# Компиляция bindings.cpp
$(PYTHON_DIR)/bindings.o: $(PYTHON_DIR)/bindings.cpp $(SRC_DIR)/GaussJordan.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Компиляция GaussJordan.cpp
$(SRC_DIR)/GaussJordan.o: $(SRC_DIR)/GaussJordan.cpp $(SRC_DIR)/GaussJordan.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Очистка артефактов сборки
clean:
	rm -f $(PYTHON_DIR)/*.o $(SRC_DIR)/*.o $(MODULE_OUTPUT)
	@echo "✓ Cleaned build artifacts"

# Пересборка
rebuild: clean all

# Показать информацию о сборке
info:
	@echo "Compiler: $(CXX)"
	@echo "CXXFLAGS: $(CXXFLAGS)"
	@echo "PY_LDFLAGS: $(PY_LDFLAGS)"
	@echo "Module output: $(MODULE_OUTPUT)"
	@echo "Python version: $(shell python3 --version)"
	@echo "pybind11 includes: $(shell python3 -m pybind11 --includes)"

.PHONY: all module clean rebuild info


