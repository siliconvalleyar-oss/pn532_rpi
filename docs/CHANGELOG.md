# CHANGELOG.md - Historial de Cambios

Todos los cambios notables en este proyecto se documentan en este archivo.

El formato se basa en [Keep a Changelog](https://keepachangelog.com/),
y este proyecto sigue [Semantic Versioning](https://semver.org/).

## [Unreleased]

### Pendiente
- [ ] Soporte de comunicación UART para PN532.
- [ ] Implementación completa de funciones gráficas OLED (círculos, triángulos).
- [ ] Lectura y verificación del firmware PN532.
- [ ] Integración con base de datos local de UIDs registrados.
- [ ] Daemon de sistema para auto-inicio.

## [0.1.0] - 2026-08-31

### Añadido
- Estructura básica del proyecto C++14 para Raspberry Pi.
- Clase `Device::Device_t` con inicialización bcm2835 y SPI.
- Driver de pantalla OLED SSD1306 vía I2C.
- Comunicación con lector NFC PN532 por bus SPI.
- Lectura de UID de tarjetas NFC.
- Visualización de información en pantalla OLED.
- Soporte de versión en tiempo de compilación (`-DVERSION`).
- Argumento de línea de comandos `--version`.
- Makefile con soporte para 32 y 64 bits.
- Scripts de instalación de dependencias (`scripts/install_deps.sh`).
- Script interactivo de configuración Git (`scripts/setup_git.sh`).
- Documentación completa (28 archivos `.md`).
- Archivos de configuración (`config/config.cfg`, `config/hardware.cfg`).
- Archivo `nlohmann/json.hpp` como placeholder.
- Licencia MIT.

### Documentación
- `README.md` con instrucciones de uso e instalación.
- `docs/ARCHITECTURE.md` y `docs/ARQUITECTURA.md`.
- `docs/API.md` con documentación de la API.
- `docs/BUILD.md` con instrucciones de compilación.
- `docs/HARDWARE.md` con diagramas de conexión.
- `docs/INSTALL.md` con guía de instalación paso a paso.
- `docs/USAGE.md` con ejemplos de uso.
- `docs/SECURITY.md`, `docs/TROUBLESHOOTING.md`, y más.

### Técnico
- Uso de `std::unique_ptr` para gestión automática de memoria.
- Namespace `Device` y `Display` para separación de responsabilidades.
- Const-correctness en métodos de acceso.
- Comentarios Doxygen en todo el código fuente.
