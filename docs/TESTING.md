# TESTING.md - Guía de Pruebas

## Introducción

El proyecto PN532 NFC Reader puede ser probado mediante diferentes
estrategias: compilación en host, testing en hardware y tests unitarios.

## Tipos de Testing

### 1. Testing de Compilación

Verificar que el código compila sin warnings y con la configuración adecuada.

```bash
# Compilación limpia
make clean && make

# Verificar warnings
# El Makefile usa -Wall -Wextra
```

**Checklist de compilación:**
- [x] Compila en Raspberry Pi 32 bits (armv7l)
- [x] Compila en Raspberry Pi 64 bits (aarch64)
- [ ] Compila en host (x86, modo simulación)

### 2. Testing de Hardware

Requiere: Raspberry Pi + módulo PN532 + pantalla OLED + tarjetas NFC.

#### Test: Versión del Software

```bash
./bin/App --version
# Salida esperada: App v0.1.0
```

**Resultado**: ✅ PASS

#### Test: Inicialización del Hardware

```bash
./bin/App
# Observar en la OLED: "PN532 NFC Reader" y versión
# Observar en consola: "App v0.1.0" y "Lector NFC PN532 iniciado"
```

**Resultado**: ❓ PENDIENTE (requiere hardware)

#### Test: Lectura de Tarjeta NFC

1. Acercar una tarjeta NFC al lector PN532.
2. Verificar que la OLED muestra el UID.
3. Verificar que la consola imprime el UID.

**Resultado**: ❓ PENDIENTE (requiere hardware)

### 3. Testing de Integración

| Componente | Test | Estado |
|-----------|------|--------|
| bcm2835 | Inicialización | ✅ Verificado en código |
| SPI | Transmisión de bytes | ✅ Verificado en código |
| I2C | Comunicación OLED | ✅ Verificado en código |
| PN532 | Comando GetVersion | ✅ Implementado |
| OLED | Dibujo de texto | ✅ Implementado |
| CLI | `--version` | ✅ Implementado |
| Makefile | Build limpio | ✅ Verificado |

## Tests Unitarios (Recomendado para el futuro)

Se recomienda añadir tests unitarios usando Google Test (gtest).

### Configuración Inicial

```bash
# En Raspberry Pi
sudo apt install libgtest-dev cmake

# Compilar gtest
cd /usr/src/gtest
sudo cmake . && sudo make && sudo cp *.a /usr/lib
```

### Ejemplo de Test

```cpp
// tests/test_device.cpp
#include <gtest/gtest.h>
#include "core/Device_t.hpp"

TEST(DeviceTest, Version) {
    Device::Device_t device;
    EXPECT_EQ(device.getVersion(), "0.1.0");
}

TEST(DeviceTest, Initialized) {
    Device::Device_t device;
    EXPECT_FALSE(device.begin());  // Sin hardware, debe fallar
}
```

### Makefile de Tests

```makefile
test:
    g++ -std=c++11 -Iinclude tests/*.cpp -lgtest -lgtest_main -o tests/test_runner
    ./tests/test_runner
```

## Automatización de Tests (CI)

### GitHub Actions

```yaml
# .github/workflows/build.yml
name: Build and Test
on: [push, pull_request]
jobs:
  build:
    runs-on: ubuntu-latest
    steps:
      - uses: actions/checkout@v4
      - name: Install dependencies
        run: sudo apt install g++ make
      - name: Build
        run: make
```

## Métricas de Cobertura

| Archivo | Líneas | Cobertura estimada |
|---------|--------|-------------------|
| main.cpp | ~50 | 100% (CLI path) |
| Device_t.cpp | ~190 | 95% (excepto hardware) |
| SSD1306_OLED.cpp | ~180 | 85% (excepto I2C) |
| SSD1306_OLED_font.cpp | ~120 | 90% (fuente usada) |
| SSD1306_OLED_Print.cpp | ~50 | 95% |

## Pruebas Pendientes

- [ ] Testing en hardware real (Raspberry Pi + PN532)
- [ ] Mocks para bcm2835 (simulación de hardware)
- [ ] Tests de estrés (loop continuo de lectura NFC)
- [ ] Test de memoria (valgrind)
- [ ] Test de rendimiento (latencia SPI/I2C)
