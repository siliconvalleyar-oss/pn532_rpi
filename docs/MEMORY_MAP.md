# MEMORY_MAP.md - Mapa de Memoria del Sistema

## Introducción

Este documento describe el mapeo de memoria del proyecto PN532 NFC Reader
en una Raspberry Pi, incluyendo el uso de GPIO, buses SPI e I2C.

## Mapa de Memoria de la Raspberry Pi

La Raspberry Pi utiliza la librería bcm2835 que mapea el hardware
a direcciones específicas en memoria. El mapeo principal es:

| Dirección Base | Peripheral | Descripción |
|----------------|-----------|-------------|
| 0x20200000 | GPIO | Pines GPIO |
| 0x20203000 | PCM | Audio PCM |
| 0x20204000 | PWM | PWM |
| 0x2020C000 | SPI | Controlador SPI |
| 0x20215000 | BSC (I2C) | Controlador I2C (vanilla) |
| 0x20218000 | BSC (I2C) | Controlador I2C (alt) |
| 0x20300000 | PCIe / USB | Controlador USB |

> Nota: En Raspberry Pi 4 (64-bit), las direcciones base cambian a 0xFE000000.

## Uso de GPIO (bcm2835)

| Pin | Función | Uso en PN532 | Uso en OLED |
|-----|---------|--------------|-------------|
| GPIO 2 | SDA1 (I2C) | — | OLED SDA |
| GPIO 3 | SCL1 (I2C) | — | OLED SCL |
| GPIO 8 | CE0 (SPI) | CS del PN532 | — |
| GPIO 9 | MISO (SPI) | MISO del PN532 | — |
| GPIO 10 | MOSI (SPI) | MOSI del PN532 | — |
| GPIO 11 | SCLK (SPI) | SCLK del PN532 | — |
| GPIO 18 | GPIO genérico | RST del PN532 | — |
| GPIO 24 | GPIO genérico | SS del PN532 | — |

## Buses de Comunicación

### Bus SPI (PN532 NFC)

- **Dispositivo**: `/dev/spidev0.0`
- **Velocidad**: 1 MHz (configurable hasta 5 MHz)
- **Modo**: 0 (CPOL=0, CPHA=0)
- **Orden de bits**: MSB primero
- **Chip Select**: CE0 (GPIO 8)

### Bus I2C (OLED SSD1306)

- **Dispositivo**: `/dev/i2c-1`
- **Velocidad**: 400 kHz (Fast Mode)
- **Dirección**: 0x3C
- **Pines**: SDA (GPIO 2), SCL (GPIO 3)

## Memoria del Proceso

### Stack

El stack principal del proceso `App` contiene:

| Variable | Tamaño Aproximado |
|----------|-------------------|
| `main()` stack frame | ~1 KB |
| `Device_t::run()` stack | ~2 KB |
| `sendCommand()` buffers | ~512 B |
| **Total estimado** | ~4 KB |

### Heap

No se utiliza memoria dinámica (`new`/`delete`). Todos los objetos
se crean con `std::unique_ptr` que utilizan el stack indirectamente.

### Datos Estáticos

| Variable | Tamaño | Descripción |
|----------|--------|-------------|
| `displayBuffer` | 1024 B | Frame buffer OLED (128×64/8) |
| `font5x7` | 475 B | Tabla de fuente (95 chars × 5 bytes) |
| `m_buffer` (Print) | 128 B | Buffer de formateo |
| **Total** | ~1619 B | |

## Límites de Compilación

| Recurso | Límite (RPi 4) |
|---------|-----------------|
| Memoria RAM | 4-8 GB |
| Memoria del proceso | ~100 MB |
| Flash (SD) | Depende de la tarjeta |

## Mapa de Memoria del Programa

```
Proceso App (binario)
┌────────────────────────────────────┐
│ Text (código)                      │ ← .text
├────────────────────────────────────┤
│ Datos inicializados (RW)           │ ← .data
├────────────────────────────────────┤
│ Datos no inicializados (BSS)       │ ← .bss
├────────────────────────────────────┤
│ Heap (no usado)                    │
├────────────────────────────────────┤
│ Stack                              │ ← crece hacia abajo
│ - main()                           │
│ - Device_t                         │
│ - bucle run()                      │
└────────────────────────────────────┘
```

## Consideraciones de Memoria

1. El frame buffer de la OLED ocupa 1 KB de memoria estática.
2. No se realizan asignaciones dinámicas (`malloc`/`new` excepto `unique_ptr`).
3. Los buffers de SPI son de pila y temporales (≤ 64 bytes).
4. El uso total de RAM del proceso es < 50 KB.
