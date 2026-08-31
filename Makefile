# Makefile para el proyecto PN532 NFC Reader
# Compatible con Raspberry Pi (32 bits y 64 bits)
# Genera el binario final en bin/App

# ============================================================
# Variables de configuración
# ============================================================

# Leer la versión del archivo VERSION
VERSION := $(shell cat VERSION)

# Compilador y flags
CXX := g++
CXXFLAGS := -Wall -Wextra -std=c++14 -O2 -DVERSION=\"$(VERSION)\"
LDFLAGS := -lbcm2835

# Directorio extra de includes (para mocks en testing)
EXTRA_INCLUDES =
MOCK_DIR =
ifdef MOCK_DIR
    EXTRA_INCLUDES += -I$(MOCK_DIR)
    LDFLAGS :=
endif

# Directorios
SRC_DIR := src
OBJ_DIR := obj
BIN_DIR := bin
INCLUDE_DIR := include

# Añadir directorio de include
CXXFLAGS += -I$(INCLUDE_DIR) $(EXTRA_INCLUDES)

# Detectar arquitectura (32 bits vs 64 bits)
ARCH := $(shell uname -m)

# Configuración específica por arquitectura
ifeq ($(ARCH), $(filter $(ARCH), armv7l armv6l))
    # Raspberry Pi 32 bits (armv6l, armv7l)
    CXXFLAGS += -DARCH_32BIT -marm
    ARCH_FLAGS := 32-bit ARM
else ifeq ($(ARCH), $(filter $(ARCH), aarch64 arm64))
    # Raspberry Pi 64 bits
    CXXFLAGS += -DARCH_64BIT
    ARCH_FLAGS := 64-bit ARM
else
    # Otros sistemas (compilación de prueba)
    ARCH_FLAGS := $(ARCH)
endif

# Definir la versión como variable de entorno para uso en el código
CXXFLAGS += -DAPPNAME=\"pn532_rpi\"

# ============================================================
# Descubrimiento automática de archivos fuente
# ============================================================

# Encontrar todos los archivos .cpp en src/ y subdirectorios
SRCS := $(shell find $(SRC_DIR) -name '*.cpp')

# Generar rutas de objetos manteniendo la jerarquía de directorios
OBJS := $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/$(SRC_DIR)/%.o,$(SRCS))

# Nombre del binario final
TARGET := $(BIN_DIR)/App

# ============================================================
# Reglas de compilación
# ============================================================

# Regla por defecto: compilar todo
.PHONY: all clean distclean install

all: $(TARGET)

# Asegurar que existen los directorios necesarios
$(OBJ_DIR)/$(SRC_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Enlazar el binario final
$(TARGET): $(OBJS)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $@ $(LDFLAGS)
	@echo "========================================"
	@echo "Compilación completada: $(TARGET)"
	@echo "Versión: $(VERSION)"
	@echo "Arquitectura: $(ARCH_FLAGS)"
	@echo "========================================"

# ============================================================
# Regla: clean - eliminar objetos pero mantener el binario
# ============================================================
clean:
	rm -rf $(OBJ_DIR)/src
	@echo "Objetos eliminados."

# ============================================================
# Regla: distclean - eliminar objetos y binario
# ============================================================
distclean: clean
	rm -rf $(BIN_DIR)/App
	@echo "Binario y objetos eliminados."

# ============================================================
# Regla: install - instalar binario en /usr/local/bin
# ============================================================
install: $(TARGET)
	@echo "Instalando en /usr/local/bin..."
	cp $(TARGET) /usr/local/bin/pn532
	@echo "Instalación completada."

# ============================================================
# Regla: run - ejecutar el binario
# ============================================================
run: $(TARGET)
	./$(TARGET)

# ============================================================
# Regla: deps - mostrar dependencias detectadas
# ============================================================
deps:
	@echo "Fuentes encontrados:"
	@echo "$(SRCS)"
	@echo "Objetos:"
	@echo "$(OBJS)"
	@echo "Arquitectura: $(ARCH)"
	@echo "Versión: $(VERSION)"
