# PN532 NFC Reader for Raspberry Pi

A C++14 project for reading NFC cards using the **PN532** NFC module on a
Raspberry Pi, with real-time display of card UIDs on an **OLED SSD1306** screen.

![Platform](https://img.shields.io/badge/Platform-Raspberry%20Pi-blue)
![Language](https://img.shields.io/badge/Language-C%2B%2B11-orange)
![License](https://img.shields.io/badge/License-MIT-green)
![Version](https://img.shields.io/badge/Version-0.1.0-brightgreen)
![Arch](https://img.shields.io/badge/Arch-32%20%7C%2064%20bit-lightgrey)

## Características

- **Lector NFC PN532** vía bus SPI
- **Pantalla OLED SSD1306** (128×64) vía bus I2C
- **Lectura de UID** de tarjetas NFC (MIFARE, etc.)
- **Visualización** de información en tiempo real en la OLED
- **Gestión automática de memoria** con `std::unique_ptr` (sin memory leaks)
- **Versión en tiempo de compilación** (`-DVERSION`)
- **Soporte 32 y 64 bits** (armv7l, aarch64)
- **Código documentado** con Doxygen

## Requisitos

| Componente | Versión mínima |
|-----------|----------------|
| Raspberry Pi | 3B, 3B+, 4B, Zero W |
| Raspberry Pi OS | 2023-10 o posterior (32 o 64 bits) |
| bcm2835 | 1.71+ |
| g++ | 10.2+ (con soporte C++14) |
| make | 4.3+ |
| git | 2.30+ |
| gh (opcional) | 2.0+ (para despliegue en GitHub) |

## Hardware Conectado

```
PN532 NFC (SPI)          OLED SSD1306 (I2C)
VCC ── 3.3V              VCC ── 3.3V
GND ── GND               GND ── GND
MOSI ─ GPIO10            SDA ── GPIO2
MISO ─ GPIO9             SCL ── GPIO3
SCK ── GPIO11
SS ── GPIO8
RST ── GPIO18
```

Consultar [HARDWARE.md](docs/HARDWARE.md) para el diagrama completo.

## Instalación

### 1. Instalar dependencias

```bash
sudo ./scripts/install_deps.sh
```

### 2. Habilitar interfaces hardware

```bash
sudo raspi-config
# Interfacing Options → SPI → Enable
# Interfacing Options → I2C → Enable
```

### 3. Compilar

```bash
make
```

## Uso

### Ver versión

```bash
./bin/App --version
# App v0.1.0
```

### Ejecutar lector NFC

```bash
./bin/App
```

Al acercar una tarjeta NFC, la OLED mostrará el UID y la consola
imprimirá el UID en formato hexadecimal.

Presionar `Ctrl+C` para salir. La memoria se libera automáticamente.

### Instalación como servicio (opcional)

```bash
sudo make install
sudo systemctl enable pn532
sudo systemctl start pn532
```

## Estructura del Proyecto

```
pn532_rpi/
├── bin/App                  # Binario ejecutable
├── config/
│   ├── config.cfg           # Configuración general
│   └── hardware.cfg         # Configuración de hardware
├── docs/                    # Documentación completa (28 archivos)
├── examples/                # Ejemplos de uso (pendientes)
├── include/
│   ├── core/Device_t.hpp    # Núcleo del dispositivo
│   ├── nlohmann/json.hpp    # Librería JSON
│   └── oled/*.hpp           # Drivers OLED (4 cabeceras)
├── scripts/
│   ├── install_deps.sh      # Instalador de dependencias
│   └── setup_git.sh         # Configuración de repositorio Git
├── src/
│   ├── main.cpp             # Punto de entrada
│   ├── Device_t.cpp         # Implementación del núcleo
│   └── oled/*.cpp           # Drivers OLED (4 fuentes)
├── Makefile                 # Sistema de compilación
├── VERSION                  # 0.1.0
├── LICENSE                  # MIT License
└── README.md
```

## Compatibilidad

| Arquitectura | Modelo | Estado |
|-------------|--------|--------|
| armv6l | Raspberry Pi Zero W | ✅ Soportado |
| armv7l | Raspberry Pi 3B/3B+ | ✅ Soportado |
| aarch64 | Raspberry Pi 4B/5 | ✅ Soportado |
| x86_64 | Desarrollo/Test | ✅ Soportado (compilación) |

## Documentación

Ver el directorio [`docs/`](docs/) para documentación completa:

| Archivo | Contenido |
|---------|-----------|
| [BUILD.md](docs/BUILD.md) | Instrucciones de compilación |
| [INSTALL.md](docs/INSTALL.md) | Guía de instalación paso a paso |
| [USAGE.md](docs/USAGE.md) | Guía de uso de la aplicación |
| [ARCHITECTURE.md](docs/ARCHITECTURE.md) | Arquitectura del sistema |
| [API.md](docs/API.md) | Documentación de la API |
| [HARDWARE.md](docs/HARDWARE.md) | Conexiones de hardware |
| [TESTING.md](docs/TESTING.md) | Guía de pruebas |
| [TROUBLESHOOTING.md](docs/TROUBLESHOOTING.md) | Solución de problemas |

## Git y Despliegue

Para configurar el repositorio Git, ejecutar:

```bash
./scripts/setup_git.sh
```

Este script preguntará interactivamente por:
- Nombre del repositorio (por defecto: `pn532_rpi`)
- Usuario de GitHub (por defecto: `siliconvalleyar-oss`)
- Visibilidad (público/privado)

## Licencia

Este proyecto está licenciado bajo la **Licencia MIT** — consultar
el archivo [LICENSE](LICENSE) para más detalles.
