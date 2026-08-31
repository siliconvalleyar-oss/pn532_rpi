# SETUP.md - Guía de Configuración Inicial

## Introducción

Esta guía describe los pasos para configurar el entorno de desarrollo
y hardware para el proyecto PN532 NFC Reader en una Raspberry Pi.

## Paso 1: Configuración del Sistema Operativo

### Instalar Raspberry Pi OS

Descargue e instale Raspberry Pi OS (32 o 64 bits) desde:
https://www.raspberrypi.com/software/operating-systems/

> **Recomendación**: Usar versión 64 bits (aarch64) para mejor rendimiento
> y compatibilidad con la versión moderna de bcm2835.

### Actualizar el Sistema

```bash
sudo apt update && sudo apt upgrade -y
sudo rpi-update  # Opcional: actualizar firmware
```

## Paso 2: Habilitar Interfaces Hardware

```bash
sudo raspi-config
```

Seleccionar:
- **Interfacing Options → SPI → Yes**
- **Interfacing Options → I2C → Yes**
- **Interfacing Options → 1-Wire → No** (no necesario)

Verificar:

```bash
# Verificar SPI
ls /dev/spidev*

# Verificar I2C
ls /dev/i2c*
i2cdetect -y 1
```

## Paso 3: Instalar Dependencias

```bash
cd /home/pi/pn532_rpi
sudo ./scripts/install_deps.sh
```

## Paso 4: Conectar el Hardware

### Diagrama de Conexión

| Componente | Pin Raspberry Pi | Pin BCM |
|-----------|-----------------|---------|
| PN532 VCC | 3.3V (Pin 1) | 3.3V |
| PN532 GND | GND (Pin 6) | GND |
| PN532 MOSI | GPIO10 (Pin 19) | GPIO10 |
| PN532 MISO | GPIO9 (Pin 21) | GPIO9 |
| PN532 SCK | GPIO11 (Pin 23) | GPIO11 |
| PN532 SS | GPIO8 (Pin 24) | GPIO8 |
| PN532 RST | GPIO18 (Pin 12) | GPIO18 |
| OLED VCC | 3.3V (Pin 1) | 3.3V |
| OLED GND | GND (Pin 6) | GND |
| OLED SDA | GPIO2 (Pin 3) | GPIO2 |
| OLED SCL | GPIO3 (Pin 5) | GPIO3 |

Ver detalles en `docs/HARDWARE.md`.

## Paso 5: Compilar el Proyecto

```bash
cd /home/pi/pn532_rpi
make
```

Verificar la compilación:

```bash
./bin/App --version
# Salida esperada: App v0.1.0
```

## Paso 6: Configurar Git (Opcional)

```bash
chmod +x scripts/setup_git.sh
./scripts/setup_git.sh
```

Sigue las instrucciones interactivas para:
1. Confirmar el nombre del repositorio (`pn532_rpi`).
2. Confirmar el usuario de GitHub (`siliconvalleyar-oss`).
3. Seleccionar visibilidad (público/privado).
4. Crear el repositorio en GitHub.

## Paso 7: Ejecutar la Aplicación

```bash
./bin/App
```

Al acercar una tarjeta NFC al lector PN532:
- La pantalla OLED mostrará: `NFC Card Detected` y el `UID`.
- La consola mostrará el UID en formato hexadecimal.

Presionar `Ctrl+C` para detener la aplicación.

## Solución de Problemas Iniciales

| Problema | Solución |
|----------|----------|
| `make: bcm2835 not found` | Ejecutar `sudo ./scripts/install_deps.sh` |
| No se detecta SPI | Verificar `raspi-config` → SPI → Enabled |
| OLED en blanco | Verificar dirección I2C con `i2cdetect -y 1` |
| PN532 no responde | Verificar conexiones SPI y pin RST |

Ver `docs/TROUBLESHOOTING.md` para más detalles.
