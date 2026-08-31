# ARCHITECTURE.md / ARQUITECTURA.md

> Nota: Este archivo cubre ambos temas (inglés y español).
> Consulte también `ARQUITECTURA.md` para la versión en español.

## Architecture Overview

```
┌─────────────────────────────────────────────────────────┐
│                    Application Layer                     │
│                    (main.cpp)                             │
└─────────────────────────────────────────────────────────┘
                          │
                          ▼
┌─────────────────────────────────────────────────────────┐
│                Device Layer (Device namespace)         │
│                 Device_t (core)                          │
└─────────────────────────────────────────────────────────┘
        │                    │                    │
        ▼                    ▼                    ▼
┌─────────────┐    ┌─────────────────┐   ┌──────────────┐
│   SPI Bus   │    │     I2C Bus     │   │   Config     │
│ (PN532 NFC) │    │ (SSD1306 OLED)  │   │   Files      │
└─────────────┘    └─────────────────┘   └──────────────┘
        │                    │
        ▼                    ▼
┌─────────────┐    ┌─────────────────┐
│   PN532     │    │   SSD1306 OLED  │
│  NFC Reader │    │  Display Driver │
└─────────────┘    └─────────────────┘
```

### Layers

1. **Application Layer**: `main.cpp` — Entry point, creates `Device_t` and calls `run()`.
2. **Device Layer**: `Device_t` — Manages SPI (PN532) and I2C (OLED).
3. **Hardware Abstraction Layer**: bcm2835 library — GPIO, SPI, I2C operations.
4. **Hardware Layer**: PN532 NFC module, SSD1306 OLED display.

### Design Patterns

- **RAII**: Resources acquired in `begin()`, released in destructor.
- **Smart Pointers**: `std::unique_ptr` for automatic memory management.
- **Singleton-like**: Single `Device_t` instance managed by `unique_ptr`.
- **Command Pattern**: SPI commands encapsulated in `sendCommand()`.

---

## Arquitectura del Sistema

```
┌─────────────────────────────────────────────────────────┐
│                    Capa de Aplicación                    │
│                    (main.cpp)                            │
└─────────────────────────────────────────────────────────┘
                          │
                          ▼
┌─────────────────────────────────────────────────────────┐
│         Capa de Dispositivo (namespace Device)           │
│                 Device_t (core)                          │
└─────────────────────────────────────────────────────────┘
        │                    │                    │
        ▼                    ▼                    ▼
┌─────────────┐    ┌─────────────────┐   ┌──────────────┐
│   Bus SPI   │    │    Bus I2C      │   │   Config     │
│ (PN532 NFC) │    │ (SSD1306 OLED)  │   │   Files      │
└─────────────┘    └─────────────────┘   └──────────────┘
        │                    │
        ▼                    ▼
┌─────────────┐    ┌─────────────────┐
│   PN532     │    │  SSD1306 OLED   │
│  Lector NFC │    │  Driver Display │
└─────────────┘    └─────────────────┘
```

### Capas

1. **Capa de Aplicación**: `main.cpp` — Punto de entrada, crea `Device_t` y llama a `run()`.
2. **Capa de Dispositivo**: `Device_t` — Gestiona SPI (PN532) e I2C (OLED).
3. **Capa de Abstracción de Hardware**: librería bcm2835 — operaciones GPIO, SPI, I2C.
4. **Capa de Hardware**: módulo PN532, pantalla OLED SSD1306.

### Patrones de Diseño

- **RAII**: Recursos adquiridos en `begin()`, liberados en el destructor.
- **Smart Pointers**: `std::unique_ptr` para gestión automática de memoria.
- **Command Pattern**: Comandos SPI encapsulados en `sendCommand()`.
