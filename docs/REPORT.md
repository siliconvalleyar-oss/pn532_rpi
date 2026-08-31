# REPORT.md - Reporte del Proyecto

## Información del Proyecto

| Campo | Valor |
|-------|-------|
| Nombre | PN532 NFC Reader |
| Nombre del repositorio | pn532_rpi |
| Versión | 0.1.0 |
| Lenguaje | C++14 |
| Plataforma objetivo | Raspberry Pi (32 y 64 bits) |
| Licencia | MIT |
| Propietario de GitHub | siliconvalleyar-oss |

## Resumen Ejecutivo

El proyecto PN532 NFC Reader implementa un sistema completo para leer
tarjetas NFC mediante el módulo PN532 en una Raspberry Pi. El lector
se comunica por bus SPI con la Raspberry Pi y muestra la información
en una pantalla OLED SSD1306 (128×64 píxeles) conectada por I2C.

El software está escrito en C++14 y utiliza la librería bcm2835 para
el acceso a bajo nivel del hardware (GPIO, SPI, I2C).

## Características Implementadas

1. **Inicialización de hardware**: bcm2835, SPI, PN532, OLED.
2. **Lectura de UID**: Extrae el UID de tarjetas NFC tipo A.
3. **Visualización**: Muestra información en pantalla OLED.
4. **Gestión de memoria**: Uso de `std::unique_ptr` (sin memory leaks).
5. **Versionado**: Versión de compilación via `-DVERSION`.
6. **CLI**: Argumento `--version` muestra la versión y termina.
7. **Arquitectura dual**: Compatibilidad 32 y 64 bits.
8. **Documentación completa**: 28 archivos `.md` informativos.

## Estructura de Archivos

```
pn532_rpi/
├── bin/App                      # Binario final
├── config/
│   ├── config.cfg               # Configuración general
│   └── hardware.cfg             # Configuración de hardware
├── docs/                        # 28 archivos de documentación
├── include/
│   ├── core/Device_t.hpp
│   ├── oled/*.hpp (4 archivos)
│   └── nlohmann/json.hpp
├── scripts/
│   ├── install_deps.sh
│   └── setup_git.sh
├── src/
│   ├── main.cpp
│   ├── Device_t.cpp
│   └── oled/*.cpp (4 archivos)
├── Makefile
├── VERSION
├── LICENSE
├── README.md
└── generate_basic_src.sh
```

## Archivos de Código

| Archivo | Líneas | Descripción |
|---------|--------|-------------|
| `src/main.cpp` | ~45 | Punto de entrada, gestión de CLI |
| `src/Device_t.cpp` | ~190 | Lógica del lector NFC PN532 |
| `include/core/Device_t.hpp` | ~95 | Cabecera Device_t |
| `src/oled/SSD1306_OLED.cpp` | ~180 | Driver OLED principal |
| `src/oled/SSD1306_OLED_font.cpp` | ~170 | Fuente 5x7 |
| `src/oled/SSD1306_OLED_graphics.cpp` | ~60 | Funciones gráficas |
| `src/oled/SSD1306_OLED_Print.cpp` | ~45 | Clase Print |

## Métricas

- **Líneas de código total**: ~750 (C++ + headers)
- **Archivos de código**: 6 `.cpp` + 6 `.hpp` = 12
- **Archivos de documentación**: 28 `.md` en docs/ + 1 `README.md`
- **Scripts**: 3 scripts de shell
- **Archivos de configuración**: 2 `.cfg`

## Estado del Proyecto

| Característica | Estado |
|----------------|--------|
| Compilación con `make` | ✅ Funcional |
| Soporte 32 bits | ✅ Implementado |
| Soporte 64 bits | ✅ Implementado |
| Lectura NFC PN532 | ✅ (simplificado) |
| Pantalla OLED SSD1306 | ✅ (funcional) |
| Gestión de memoria | ✅ con `unique_ptr` |
| Documentación | ✅ Completa |
| Tests unitarios | ❌ Pendientes |
| CI/CD | ❌ Pendientes |
