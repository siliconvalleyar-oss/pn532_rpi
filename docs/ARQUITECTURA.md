# ARQUITECTURA.md - Arquitectura del Sistema

## Visión General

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
        │                    │
        ▼                    ▼
┌─────────────┐    ┌─────────────────┐
│   Bus SPI   │    │    Bus I2C      │
│ (PN532 NFC) │    │ (SSD1306 OLED)  │
└─────────────┘    └─────────────────┘
        │                    │
        ▼                    ▼
┌─────────────┐    ┌─────────────────┐
│   PN532     │    │  SSD1306 OLED   │
│  Lector NFC │    │  Driver Display │
└─────────────┘    └─────────────────┘
```

## Capas del Sistema

### 1. Capa de Aplicación
- **Archivo**: `src/main.cpp`
- **Responsabilidad**: Punto de entrada del programa.
- Crea una instancia de `Device::Device_t` usando `std::unique_ptr`.
- Procesa argumentos de línea de comandos (`--version`).
- Llama al método `run()` del dispositivo.

### 2. Capa de Dispositivo (Core)
- **Archivos**: `include/core/Device_t.hpp`, `src/Device_t.cpp`
- **Responsabilidad**: Orquestar todos los componentes del sistema.
- Inicializa bcm2835 (GPIO, SPI, I2C).
- Comunica con el PN532 vía SPI.
- Lee tarjetas NFC y extrae el UID.
- Muestra información en la pantalla OLED.

### 3. Driver OLED (Display)
- **Archivos**: `include/oled/*.hpp`, `src/oled/*.cpp`
- **Responsabilidad**: Controlar la pantalla SSD1306.
- Inicialización vía I2C a 400 kHz.
- Gestión del buffer de 1024 bytes (128×64/8).
- Funciones de dibujo: píxeles, líneas, rectángulos, texto.

### 4. Librería bcm2835
- **Responsabilidad**: Acceso a bajo nivel al hardware de la Raspberry Pi.
- GPIO, SPI, I2C, temporizadores.

## Diagrama de Comunicación

```
main.cpp
    │
    │ crea
    ▼
Device_t ──────► bcm2835 (SPI) ──────► PN532 NFC
    │
    └──► SSD1306_OLED ──────► bcm2835 (I2C) ──────► OLED Display
```

## Decisión de Diseño

- **std::unique_ptr**: Garantiza liberación automática de memoria.
- **Namespace**: Separa claramente el núcleo del dispositivo (`Device`) de los drivers (`Display`).
- **Const-correctness**: Métodos que no modifican el estado son `const`.
- **RAII**: La inicialización hardware se hace en `begin()`, la limpieza en destructores.
