# DESING.md - Diseño del Sistema

> Nota: Este archivo se mantiene con el nombre "DESING.md" según
> especificación del proyecto, aunque el nombre correcto en inglés sería
> "DESIGN.md".

## Diseño General

### Principios Rectores

1. **Simplicidad**: El código debe ser fácil de leer y mantener.
2. **Modularidad**: Separación clara entre capas (app, core, driver, HW).
3. **Robustez**: Manejo de errores explícito en cada nivel.
4. **Portabilidad**: Compatibilidad con Raspberry Pi 32 y 64 bits.
5. **Eficiencia**: Uso mínimo de memoria y CPU (importante en embedded).

### Arquitectura por Capas

```
┌──────────────────────────────────────────────┐
│ main.cpp  (Application Layer)                │
│ - main()                                     │
│ - parseArguments()                           │
└──────────────────────────────────────────────┘
                          │
                          ▼
┌──────────────────────────────────────────────┐
│ Device::Device_t  (Core Layer)               │
│ - begin()         [init SPI, PN532, OLED]    │
│ - run()           [main loop]                │
│ - sendCommand()   [SPI transaction]          │
│ - readUID()       [read NFC card UID]        │
│ - checkFirmwareVersion()                     │
└──────────────────────────────────────────────┘
                          │
            ┌─────────────┼─────────────┐
            ▼             ▼             ▼
┌────────────────┐ ┌────────────┐ ┌──────────┐
│ SSD1306_OLED   │ │ bcm2835    │ │  PN532   │
│ (Display)      │ │ (HAL)      │ │ (Device) │
│ - begin()      │ │ - SPI      │ │ - SPI    │
│ - display()    │ │ - I2C      │ │ - GPIO   │
│ - drawPixel()  │ │ - GPIO     │ │          │
│ - drawLine()   │ │            │ │          │
└────────────────┘ └────────────┘ └──────────┘
```

### Modelo de Memoria

- **std::unique_ptr**: Gestión automática de objetos.
- **Display Buffer**: 1024 bytes estáticos para el frame buffer OLED.
- **SPI Buffers**: Pila (stack) para buffers de transmisión.
- **No malloc dinámico**: Todo se asigna en stack o como miembro estático.

### Comunicación con el PN532

El PN532 comunica por SPI con el siguiente protocolo:

1. **Selección del chip**: GPIO baja en pin SS (P1-24).
2. **Transmisión**: Datos MSB primero.
3. **Reloj**: Hasta 5 MHz (usamos 1 MHz para seguridad).
4. **Frame**: Comandos con encabezado, payload y checksum.

### Inicialización del OLED

1. **I2C a 400 kHz**.
2. **Secuencia de comandos**: ~20 comandos de inicialización.
3. **Charge pump**: Habilitado para alimentación interna.
4. **Buffer**: Limpiado en memoria antes de primera exhibición.

### Diagrama de Secuencia (Booting)

```
main() ──► Device_t()
              │
              ▼
          begin() ──► bcm2835_init()
              │
              ├──► initSPI()
              │
              ├──► checkFirmwareVersion()
              │
              └──► m_display->begin() (OLED I2C init)
              │
              ▼
          run() ──► loop { readUID() }
                      │
                      ├──► sendCommand(INLIST)
                      │
                      └──► display->print(UID)
```

## Decisiones de Diseño

| Decisión | Justificación |
|----------|--------------|
| std::unique_ptr | RAII garantiza liberación de memoria sin delete explícito |
| Namespace Device/Display | Separación clara de responsabilidades |
| SPI @ 1 MHz | Mayor fiabilidad que 5 MHz en cables largos |
| I2C @ 400 kHz | Velocidad estándar para SSD1306 |
| Fuente 5x7 estática | Sin dependencia externa, memoria constante |
| Makefile | Sin dependencia de build systems externos |
