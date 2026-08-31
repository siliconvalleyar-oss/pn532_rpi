# USAGE.md - Guía de Uso

## Introducción

El lector NFC PN532 con pantalla OLED es una aplicación de C++ que
permite leer tarjetas NFC y mostrar información en una pantalla OLED
conectada a una Raspberry Pi.

## Compilación

```bash
cd /home/pi/pn532_rpi
make
```

## Uso Básico

### Ver la versión del software

```bash
./bin/App --version
# Salida: App v0.1.0
```

### Ejecutar la aplicación

```bash
./bin/App
```

Al iniciar, la aplicación mostrará en la pantalla OLED:

```
PN532 NFC Reader
v0.1.0
```

Y en la consola:

```
App v0.1.0
Lector NFC PN532 iniciado. Presiona Ctrl+C para salir.
```

### Lectura de una tarjeta NFC

1. Acerque una tarjeta NFC compatible (tarjeta MIFARE, smartphone NFC)
   al lector PN532 a una distancia de 0-5 cm.
2. La pantalla OLED mostrará:

```
NFC Card Detected
UID: XXXXXXXX
```

3. La consola mostrará el UID en formato hexadecimal:

```
Tarjeta NFC detectada - UID: AA BB CC DD
```

4. La aplicación continuará leyendo nuevas tarjetas.

### Detener la aplicación

Presione `Ctrl+C` para terminar el programa. La memoria se liberará
automáticamente gracias a `std::unique_ptr`.

## Argumentos de Línea de Comandos

| Argumento | Descripción |
|-----------|-------------|
| `--version` | Muestra la versión del software y termina. |
| `-v` | Alias corto para `--version`. |
| (ninguno) | Ejecuta el bucle principal de lectura NFC. |

Ejemplos:

```bash
./bin/App --version
./bin/App -v
./bin/App
```

## Instalación como Servicio

```bash
sudo make install
sudo systemctl enable pn532
sudo systemctl start pn532

# Ver estado
sudo systemctl status pn532

# Ver logs
journalctl -u pn532 -f
```

## Configuración

La aplicación lee configuración de:

- `config/config.cfg` — Configuración general (idioma, versión, parámetros NFC).
- `config/hardware.cfg` — Configuración de hardware (pines GPIO, direcciones).

Editar estos archivos para personalizar el comportamiento.

## Salida Esperada

### Consola

```
PN532 detectado - Firmware: 1.6
App v0.1.0
Lector NFC PN532 iniciado. Presiona Ctrl+C para salir.
Tarjeta NFC detectada - UID: 04 AB CD EF 12
Tarjeta NFC detectada - UID: 04 12 34 56 78
```

### Pantalla OLED

```
┌──────────────────────────────┐
│ NFC Card Detected            │
│ UID: 04ABCDEF12              │
└──────────────────────────────┘
```

## Uso como Librería

La clase `Device::Device_t` puede usarse como librería en otros proyectos:

```cpp
#include <memory>
#include "core/Device_t.hpp"

int main() {
    auto device = std::make_unique<Device::Device_t>();
    device->begin();
    device->run();
    return 0;
}
```

Compilar con:

```bash
g++ -std=c++11 -Iinclude main.cpp src/Device_t.cpp \
    src/oled/SSD1306_OLED.cpp src/oled/SSD1306_OLED_font.cpp \
    src/oled/SSD1306_OLED_graphics.cpp src/oled/SSD1306_OLED_Print.cpp \
    -o app -lbcm2835
```
