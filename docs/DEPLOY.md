# DEPLOY.md - Guía de Despliegue

## Introducción

Este documento describe cómo desplegar el proyecto PN532 NFC Reader en una
Raspberry Pi de producción.

## Despliegue Local

### Opción 1: Desde el repositorio (recomendado)

```bash
# Clonar el repositorio
git clone https://github.com/siliconvalleyar-oss/pn532_rpi.git
cd pn532_rpi

# Instalar dependencias
sudo ./scripts/install_deps.sh

# Compilar
make

# Ejecutar
./bin/App
```

### Opción 2: Instalación como servicio

```bash
# Compilar
make

# Instalar binario
sudo make install

# Crear servicio systemd
sudo tee /etc/systemd/system/pn532.service << 'EOF'
[Unit]
Description=PN532 NFC Reader Service
After=network.target

[Service]
Type=simple
ExecStart=/usr/local/bin/pn532
Restart=on-failure
User=pi
Group=pi

[Install]
WantedBy=multi-user.target
EOF

# Habilitar y iniciar
sudo systemctl enable pn532
sudo systemctl start pn532
```

### Opción 3: Autostart con LXDE-pi

Editar el archivo de autostart:

```bash
mkdir -p ~/.config/lxsession/LXDE-pi
echo "@/home/pi/pn532_rpi/bin/App" >> ~/.config/lxsession/LXDE-pi/autostart
```

## Despliegue Remoto

### Usando rsync

```bash
rsync -avz --exclude='.git' --exclude='obj' /local/pn532_rpi pi@raspberrypi:/home/pi/pn532_rpi
ssh pi@raspberrypi "cd /home/pi/pn532_rpi && make && sudo make install"
```

### Usando un script de despliegue

Se puede crear un script `deploy.sh` que automatice:

1. Compilación local.
2. Transferencia de archivos.
3. Instalación en el dispositivo destino.
4. Reinicio del servicio.

## Verificación Post-Despliegue

```bash
# Verificar versión
./bin/App --version

# Verificar que el servicio está corriendo
sudo systemctl status pn532

# Ver dispositivos I2C y SPI detectados
ls /dev/spidev*
i2cdetect -y 1
```

## Rollback

Si el nuevo despliegue falla:

```bash
# Restaurar versión anterior
cd /home/pi/pn532_rpi
git stash
make clean && make
sudo systemctl restart pn532
```

## Consideraciones

- Siempre prueba en un entorno de staging antes de producción.
- Mantén copias de seguridad de la configuración (`config/`).
- Monitorea los logs del sistema: `journalctl -u pn532 -f`.
