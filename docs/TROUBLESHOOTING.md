# TROUBLESHOOTING.md - Solución de Problemas

## Problemas Comunes

### 1. No se detecta el PN532 (SPI)

**Síntoma**: La aplicación se inicia pero no detecta el PN532.
Muestra "PN532 not found" en la OLED.

**Posibles causas y soluciones**:

1. **SPI no habilitado**
   ```bash
   sudo raspi-config
   # Interfacing Options → SPI → Enable
   ```
   Verificar:
   ```bash
   ls /dev/spidev*
   # Debe mostrar /dev/spidev0.0 y /dev/spidev0.1
   ```

2. **Conexiones incorrectas**
   Verificar conexión del cableado:
   - VCC → 3.3V
   - GND → GND
   - MOSI → GPIO10
   - MISO → GPIO9
   - SCK → GPIO11
   - SS → GPIO8
   - RST → GPIO18

3. **Pin SS incorrecto**: El código usa CE0 (GPIO8). Si usa CE1,
   cambiar en `Device_t.cpp`:
   ```cpp
   bcm2835_spi_chipSelect(BCM2835_SPI_CS0);
   ```
   A `BCM2835_SPI_CS1`.

4. **Velocidad SPI demasiado alta**
   Reducir el clock divider en `initSPI()`:
   ```cpp
   bcm2835_spi_setClockDivider(BCM2835_SPI_CLOCK_DIVIDER_512);
   ```

### 2. OLED no muestra nada (I2C)

**Síntoma**: La pantalla OLED está en blanco o negra.

**Soluciones**:

1. **Verificar dirección I2C**
   ```bash
   i2cdetect -y 1
   # Buscar 0x3C o 0x3D en la tabla
   ```

2. **I2C no habilitado**
   ```bash
   sudo raspi-config
   # Interfacing Options → I2C → Enable
   ```

3. **Voltaje incorrecto**: Asegurar que OLED funciona a 3.3V, no 5V.

4. **Fuente de fuente 5x7 corrupta**: Verificar que `font5x7` está bien definida.

5. **Timing de inicialización**: Añadir retardo después de alimentar:
   ```cpp
   std::this_thread::sleep_for(std::chrono::milliseconds(100));
   ```

### 3. El binario se cierra inmediatamente

**Síntoma**: `./bin/App` se ejecuta pero termina sin mostrar nada.

**Causas comunes**:

1. **bcm2835 no instalado**
   ```bash
   sudo ./scripts/install_deps.sh
   ```

2. **Permisos de GPIO insuficientes**
   Agregar usuario al grupo `gpio`:
   ```bash
   sudo usermod -a -G gpio pi
   # Reiniciar sesión
   ```

3. **Ejecutar con sudo** para acceder a hardware:
   ```bash
   sudo ./bin/App
   ```

### 4. Error: "bcm2835 not found" al compilar

**Solución**: La librería bcm2835 no está instalada o no está en el path.

```bash
# Instalar bcm2835
sudo ./scripts/install_deps.sh

# Verificar instalación
pkg-config --exists bcm2835 && echo "OK" || echo "FAIL"

# Si falla, compilar manualmente:
wget http://www.airspayce.com/mikem/bcm2835/bcm2835-1.71.tar.gz
tar xzf bcm2835-1.71.tar.gz
cd bcm2835-1.71
./configure && make && sudo make install
```

### 5. Warnings de compilación

**Síntoma**: Mensajes con `-Wall -Wextra`.

**Solución común**:
- Asegurar casteo correcto de tipos: `(int16_t)`, `(uint8_t)`.
- Agregar includes faltantes (`<cstdlib>` para `abs()`).
- Revisar uso de variables no inicializadas.

### 6. Versión no se muestra

**Síntoma**: `--version` no funciona o muestra "v0.0.0".

**Solución**: El Makefile debe inyectar la versión:
```bash
cat VERSION
# Debe mostrar "0.1.0"
make clean && make
./bin/App --version
```

## Herramientas de Diagnóstico

```bash
# Verificar dispositivos SPI
ls -la /dev/spidev*

# Verificar dispositivos I2C
ls -la /dev/i2c*
i2cdetect -y 1

# Verificar GPIO
gpio readall

# Monitorear SPI
sudo cat /dev/spidev0.0  # (puede requerir configuración adicional)

# Logs del kernel
dmesg | grep -i spi
dmesg | grep -i i2c
```

## Recuperación de Emergencia

Si el sistema se cuelga:
1. Ctrl+C para terminar el proceso.
2. Si está bloqueado: `sudo reboot` (si SSH disponible).
3. Verificar conexiones de hardware.
4. Ejecutar `sudo ./scripts/install_deps.sh` para reinstalar bcm2835.
