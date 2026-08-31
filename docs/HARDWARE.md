# HARDWARE.md - Guía de Hardware

## Lista de Componentes

| Componente | Modelo | Descripción |
|-----------|--------|-------------|
| 1 | Raspberry Pi 4B/3B+/Zero W | Placa base |
| 1 | PN532 NFC Module | Lector NFC (SPI/I2C/UART) |
| 1 | OLED SSD1306 0.96" | Pantalla OLED 128×64 (I2C) |
| 1 | Resistencia 10kΩ | Pull-up (opcional) |
| Cables de puente | - | Para conexiones |

## Conexiones PN532 (SPI)

### Pinout del PN532 (SPI)

```
PN532         Raspberry Pi (BCM GPIO)
---------     -----------------------
VCC     ────► 3.3V (Pin 1)
GND     ────► GND (Pin 6)
MOSI    ────► GPIO10/MOSI (Pin 19)
MISO    ────► GPIO9/MISO (Pin 21)
SCK     ────► GPIO11/SCLK (Pin 23)
SS      ────► GPIO8/CE0 (Pin 24)
RST     ────► GPIO18 (Pin 12)
```

### Pinout del OLED SSD1306 (I2C)

```
OLED              Raspberry Pi (BCM)
--------          -------------------
VCC     ──────►   3.3V (Pin 1)
GND     ──────►   GND (Pin 6)
SCL     ──────►   GPIO3/SCL (Pin 5)
SDA     ──────►   GPIO2/SDA (Pin 3)
```

## Diagrama de Conexiones

```
                      Raspberry Pi
                    ┌─────────────────┐
                    │                 │
   3.3V ◄───────────┤ 1    ◄───── GND │
   GPIO8 (CE0) ◄────┤ 24            6 │◄─ GND
   GPIO10 (MOSI) ◄──┤ 19            5 │ SCL (GPIO3)
   GPIO9 (MISO) ◄───┤ 21            3 │ SDA (GPIO2)
   GPIO11 (SCLK) ◄──┤ 23           12 │ RST (GPIO18)
   GPIO8 ◄──────────┤ 24             │
                    │                 │
                    └─────────────────┘
                     │    │    │
                     │    │    │
              ┌──────┘    │    └──────┐
              │           │           │
         ┌────▼──┐   ┌───▼───┐   ┌─────▼──┐
         │ PN532 │   │OLED    │  │Pull-up │
         │  NFC  │   │SSD1306 │  │10kΩ    │
         └───────┘   └────────┘  └────────┘
```

## Configuración de Hardware

### Habilitar Interfaces

```bash
# Configurar Raspberry Pi
sudo raspi-config

# Interfaces → SPI → Habilitar
# Interfaces → I2C → Habilitar
```

### Verificar Dispositivos Conectados

```bash
# Ver dispositivos SPI
ls /dev/spidev*

# Ver dispositivos I2C
i2cdetect -y 1

# Buscar PN532 (no aparece en i2cdetect, usa SPI)
# Buscar OLED (0x3C en la escaneo I2C)
```

## Configuración de Pines (config/hardware.cfg)

```ini
[gpio]
spi_mosi = 10
spi_miso = 9
spi_sclk = 11
spi_cs = 8
pn532_reset = 18
pn532_ss = 24

[oled]
i2c_address = 0x3C
width = 128
height = 64
```

## Consideraciones

- El PN532 funciona a 3.3V. No conectar a 5V.
- La pantalla OLED también funciona a 3.3V.
- Usar resistencias pull-up (4.7kΩ) en SDA y SCL si la pantalla no las incluye.
- El cableado debe ser corto para evitar ruido en SPI.
- Si se usa PN532 en I2C, conecte el pin de selección de dirección (SDA) según el módulo.
