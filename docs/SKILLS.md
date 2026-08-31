# SKILLS.md - Habilidades Técnicas del Proyecto

## Introducción

Este documento detalla las habilidades técnicas requeridas y desarrolladas
durante el proyecto PN532 NFC Reader. Útil para la gestión del equipo y
para futuras contrataciones.

## Habilidades Técnicas Necesarias

### Hardware (Raspberry Pi)

| Habilidad | Nivel | Descripción |
|-----------|-------|-------------|
| GPIO | Intermedio | Configuración de pines, alt/avd |
| SPI | Avanzado | Comunicación maestro-esclavo, modo, clock |
| I2C | Intermedio | Maestro, direcciones, velocidad |
| Circuit Design | Básico | Conexiones de cables, pull-ups |

### Software (C++)

| Habilidad | Nivel | Descripción |
|-----------|-------|-------------|
| C++14 | Avanzado | Smart pointers, RAII, lambdas, constexpr |
| STL | Intermedio | std::string, std::unique_ptr, std::chrono |
| Memory Management | Avanzado | RAII, unique_ptr, stack vs heap |
| Templates | Básico | Plantilla de fuentes |
| OOP | Avanzado | Clases, herencia, namespaces |

### Librerías

| Habilidad | Nivel | Descripción |
|-----------|-------|-------------|
| bcm2835 | Intermedio | GPIO, SPI, I2C en Raspberry Pi |
| std::thread | Intermedio | Multithreading, sleep_for |
| nlohmann/json | Básico | Placeholder incluido |

### Herramientas

| Habilidad | Nivel | Descripción |
|-----------|-------|-------------|
| Make | Intermedio | Makefiles con patrones, variables |
| Git | Intermedio | Init, commit, push, branches |
| Shell scripting | Intermedio | Bash scripts para instalación |
| GCC/G++ | Intermedio | Flags de compilación, warnings |

### Documentación

| Habilidad | Nivel | Descripción |
|-----------|-------|-------------|
| Doxygen | Intermedio | Comentarios de código |
| Markdown | Avanzado | Documentación técnica |
| PlantUML | Básico | Diagramas de texto |

## Habilidades Desarrolladas

### Durante el Proyecto

1. **Gestión de memoria en sistemas embebidos**
   - Técnica: `std::unique_ptr`, buffers estáticos.
   - Resultado: Sin fugas de memoria.

2. **Comunicación SPI con protocolo personalizado**
   - Técnica: bcm2835_spi_transfer().
   - Resultado: Comunicación bidireccional con PN532.

3. **Control de pantalla OLED SSD1306**
   - Técnica: Frame buffer de 1024 bytes, comandos I2C.
   - Resultado: Visualización de texto y gráficos simples.

4. **Detección de arquitectura en tiempo de compilación**
   - Técnica: `uname -m` + flags condicionales `-DARCH_*`.
   - Resultado: Binario funciona en 32 y 64 bits.

5. **Inyección de versión en tiempo de compilación**
   - Técnica: `$(shell cat VERSION)` + `-DVERSION`.
   - Resultado: Versión disponible como macro y `--version`.

## Habilidades Futuras Recomendadas

- **CMake**: Migrar desde Makefile para proyectos más grandes.
- **CI/CD**: GitHub Actions para builds automatizados.
- **Testing**: Google Test/ Catch2 para tests unitarios.
- **Embedded Linux**: systemd, daemon management.
- **IoT Security**: TLS, certificate management.
- **Concurrency**: std::mutex, std::async para operaciones no bloqueantes.
