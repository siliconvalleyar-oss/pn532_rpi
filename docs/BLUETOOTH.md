# BLUETOOTH.md - Comunicación Bluetooth (Opcional)

## Introducción

Este documento describe la integración opcional de comunicación Bluetooth
con el lector NFC PN532 en Raspberry Pi.

## Contexto

El proyecto PN532 NFC Reader está diseñado principalmente para comunicación
por SPI y I2C. Sin embargo, el módulo PN532 también puede configurarse para
comunicarse por UART, lo que permitiría una conexión inalámbrica mediante
un adaptador Bluetooth UART (como HC-05 o HC-06).

## Configuración de Bluetooth

### 1. Habilitar Bluetooth en Raspberry Pi

```bash
sudo apt-get install bluetooth bluez blueman
sudo systemctl enable bluetooth
```

### 2. Emparejar con un dispositivo

```bash
bluetoothctl
# scan on
# pair <MAC>
# trust <MAC>
# connect <MAC>
```

### 3. Configuración del PN532 en modo UART

El PN532 puede configurarse para comunicarse por UART modificando:
- El cableado de conexiones UART (TX, RX).
- La velocidad de bauds (9600 por defecto).

### 4. Uso con Bluetooth RFCOMM

```bash
# Enlazar el dispositivo Bluetooth como puerto serie
sudo rfcomm bind /dev/rfcomm0 <MAC_BLUETOOTH>
```

## Notas de Implementación Futura

- Actualmente, el código del proyecto está implementado para comunicación SPI.
- La integración de Bluetooth requeriría modificaciones en `Device_t` para
  usar UART en lugar de SPI.
- Se recomienda mantener la comunicación cableada (SPI/I2C) para la versión
  inicial por su mayor fiabilidad y menor latencia.

## Configuración Bluetooth en config.cfg

```ini
[bluetooth]
# Habilitar comunicación Bluetooth (experimental)
enabled = false

# Dirección MAC del dispositivo Bluetooth remoto
remote_mac = 00:11:22:33:44:55

# Puerto RFCOMM
rfcomm_port = /dev/rfcomm0
```

## Consideraciones de Seguridad

- Las comunicaciones Bluetooth deben usar autenticación.
- El emparejamiento debe hacerse con códigos PIN seguros.
- Evite transmitir datos sensibles sin cifrar sobre Bluetooth.
