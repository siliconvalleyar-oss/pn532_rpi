# PROMPT.md - Prompt Original del Proyecto

> Este archivo contiene el prompt original utilizado para generar este
> proyecto. Se incluye como referencia histórica.

---

**INSTRUCCIONES COMPLETAS PARA EL ASISTENTE (PROMPT ÚNICO Y DEFINITIVO)**

El asistente debe generar un proyecto C++ completo para Raspberry Pi (compatible
con 32 y 64 bits) que use la librería bcm2835, siguiendo la estructura de
carpetas y archivos detallada. El proyecto debe ser autocontenido, compilable
con `make`, e incluir todo el código fuente, cabeceras, scripts de instalación,
documentación y archivos de configuración.

El proyecto es para un dispositivo PN532 lector de NFC conectado a una Raspberry Pi.

## Estructura de carpetas

- `bin/` — Binario final (`pn532`)
- `config/` — Archivos de configuración (`config.cfg`, `hardware.cfg`)
- `docs/` — Documentación completa (28 archivos `.md`)
- `examples/` — Directorio vacío para ejemplos
- `include/` — Cabeceras del proyecto (`core/`, `drivers/`, `engine/`,
  `libraries/`, `nlohmann/`, `oled/`, `security/`)
- `scripts/` — Scripts de instalación (`install_deps.sh`, `setup_git.sh`)
- `src/` — Código fuente (`main.cpp`, `Device_t.cpp`, `oled/*.cpp`)
- `Makefile`, `VERSION`, `LICENSE`, `README.md`, `generate_basic_src.sh`

## Requisitos funcionales

- Usar librería bcm2835 para GPIO, SPI, I2C.
- Incluir `#include <memory>` en todo el código.
- Namespace `Device` con clase `Device_t`.
- `main.cpp` con formato específico usando `std::unique_ptr`.
- Método `run()` con lógica principal demostrando bcm2835.
- Sin `new`/`delete` explícitos.

## Versión en tiempo de compilación

- Leer versión de `VERSION`, pasar como `-DVERSION`.
- Mostrar versión al iniciar.
- Support `--version` argument.

## Repositorio Git

- `git init`, `commit`, `push`.
- Script `setup_git.sh` interactivo.
- Verificar `gh` CLI.

## Metadatos del Proyecto

- Nombre del proyecto: `pn532_rpi`
- Usuario Git: `siliconvalleyar-oss`
- Credenciales locales en la PC.

Ver archivo original en la raíz del proyecto.
