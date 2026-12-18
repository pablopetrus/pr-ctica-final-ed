# =============================================================================
#  Makefile - Práctica final ED (Sistema de gestión de matrículas)
#  Compilador: g++ (GCC) en Ubuntu
#
#  Estructura:
#    include/   cabeceras (.h)
#    src/       fuentes (.cpp)
#    data/      ficheros de datos
#    doc/       documentación escrita (pruebas, eficiencia)
#    build/     TODO lo generado (objetos, dependencias, ejecutable, doxygen)
#               -> se puede borrar entero con `make clean`
# =============================================================================

CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -pedantic -g
CPPFLAGS := -Iinclude -MMD -MP
LDFLAGS  :=

SRC_DIR   := src
BUILD_DIR := build
OBJ_DIR   := $(BUILD_DIR)/obj
BIN_DIR   := $(BUILD_DIR)/bin
DOC_DIR   := $(BUILD_DIR)/doc

TARGET := $(BIN_DIR)/matriculas
SRCS   := $(wildcard $(SRC_DIR)/*.cpp)
OBJS   := $(SRCS:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)
DEPS   := $(OBJS:.o=.d)

# ---- Objetivos principales ---------------------------------------------------
all: $(TARGET)

$(TARGET): $(OBJS) | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

$(OBJ_DIR) $(BIN_DIR) $(DOC_DIR):
	mkdir -p $@

# ---- Utilidades --------------------------------------------------------------
run: $(TARGET)
	./$(TARGET)

# Compilación optimizada (para medir tiempos en el análisis de eficiencia)
release: CXXFLAGS := -std=c++17 -Wall -Wextra -pedantic -O2 -DNDEBUG
release: clean all

doc: | $(DOC_DIR)
	doxygen Doxyfile

clean:
	rm -rf $(BUILD_DIR)

# Empaqueta la entrega en ../practicafinal.tgz (sin build/)
tgz: clean
	cd .. && tar zcvf practicafinal.tgz practica_final

.PHONY: all run release doc clean tgz

# Dependencias automáticas de cabeceras (generadas por -MMD -MP)
-include $(DEPS)
