# INSTALL.md - Guía de Instalación

## Requisitos del Sistema

- **Hardware**: Raspberry Pi (3B, 3B+, 4B, Zero W o superior)
- **Sistema operativo**: Raspberry Pi OS (32 o 64 bits), o Debian/Ubuntu compatible
- **Arquitectura**: ARM (armv6l, armv7l, aarch64)

## Paso 1: Clonar el Repositorio

```bash
git clone https://github.com/siliconvalleyar-oss/pn532_rpi.git
cd pn532_rpi
```

## Paso 2: Instalar Dependencias

```bash
sudo chmod +x scripts/install_deps.sh
sudo ./scripts/install_deps.sh
```

Este script instala:
- Herramientas de compilación (`g++`, `make`, `build-essential`)
- `git`
- Librería `bcm2835` (compilada desde el repositorio oficial)
- `i2c-tools`
- GitHub CLI (opcional)

## Paso 3: Habilitar Interfaces Hardware

```bash
sudo raspi-config
```

Seleccionar:
- **Interfacing Options → SPI → Habilitar**
- **Interfacing Options → I2C → Habilitar**

Alternativamente, editar el archivo de configuración:

```bash
echo "dtparam=spi=on" | sudo tee -a /boot/config.txt
echo "dtparam=i2c_arm=on" | sudo tee -a /boot/config.txt
sudo reboot
```

## Paso 4: Compilar el Proyecto

```bash
make
```

Verificar el binario:

```bash
./bin/App --version
```

## Paso 5: Conectar el Hardware

1. Conectar el módulo PN532 al bus SPI (GPIO 10, 9, 11, 8, 18).
2. Conectar la pantalla OLED SSD1306 al bus I2C (GPIO 2, 3).
3. Alimentar todo con 3.3V.

Consultar `docs/HARDWARE.md` para detalles de conexión.

## Paso 6: Ejecutar

```bash
./bin/App
```

## Instalación como Servicio (Opcional)

```bash
sudo make install
sudo tee /etc/systemd/system/pn532.service << 'EOF'
[Unit]
Description=PN532 NFC Reader Service
After=network.target gpio.target

[Service]
Type=simple
ExecStart=/usr/local/bin/pn532
Restart=on-failure
User=pi

[Install]
WantedBy=multi-user.target
EOF

sudo systemctl daemon-reload
sudo systemctl enable pn532
sudo systemctl start pn532
```

## Verificación

- `./bin/App --version` → Muestra la versión del software.
- `i2cdetect -y 1` → Muestra la dirección 0x3C (OLED).
- `ls /dev/spidev*` → Muestra los dispositivos SPI.
