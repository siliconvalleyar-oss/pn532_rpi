# SECURITY.md - Seguridad del Proyecto

## Política de Seguridad

El proyecto PN532 NFC Reader sigue las mejores prácticas de seguridad
para software embebido en dispositivos Raspberry Pi.

## Análisis de Amenazas

| Amenaza | Riesgo | Mitigación |
|---------|--------|-----------|
| Acceso no autorizado al GPIO | Alto | Ejecutar con usuario `pi` no root |
| Lectura de datos NFC maliciosos | Medio | Validar formato de comandos |
| Intercepción de comunicación SPI/I2C | Bajo | Comunicación cableada, física |
| Buffer overflow en OLED | Medio | Validar coordenadas y tamaños |
| Firmware PN532 modificado | Bajo | Verificar versión del firmware |
| Acceso remoto vía SSH | Alto | Configurar firewall y auth. SSH |

## Buenas Prácticas Aplicadas

### 1. Gestión de Memoria

- Uso de `std::unique_ptr` previene fugas de memoria.
- No se usa `new`/`delete` directamente.
- Buffers estáticos con tamaños fijos conocidos.
- No se valida memoria dinámica dinámicamente (no hay `malloc`).

### 2. Validación de Entradas

- Validación de coordenadas de píxeles (`drawPixel`, `drawLine`).
- Validación de índices de fuente (`c >= 32 && c <= 126`).
- Verificación de punteros nulos (`nullptr`) en métodos públicos.
- Límites de buffers (tamaño máximo 64 bytes para comandos PN532).

### 3. Comunicación Hardware

- Velocidad SPI limitada a 1 MHz para estabilidad.
- Comunicación I2C a 400 kHz con dirección fija (0x3C).
- Timeout configurable para operaciones de NFC.

### 4. Privilegios

- El binario `App` no requiere permisos de root para SPI directo.
- Para acceso a GPIO real, puede requerir pertenecer al grupo `gpio`.
- No se abre ningún puerto de red en la versión actual.

### 5. Actualizaciones

- Las actualizaciones se realizan mediante `git pull` + `make`.
- No hay mecanismo de actualización automática (intencional).
- Recomendado: verificar hashes de commits antes de actualizar.

## Reportar Vulnerabilidades

Si descubre una vulnerabilidad de seguridad:

1. **No publique** la vulnerabilidad públicamente.
2. Contacte al mantenedor: `siliconvalleyar-oss` en GitHub.
3. Proporcione detalles mínimos para reproducir.
4. Espere confirmación antes de divulgar públicamente.

## Configuración Segura de Raspberry Pi

```bash
# Cambiar contraseña por defecto
passwd

# Deshabilitar acceso root SSH
sudo passwd -l root

# Configurar firewall (ufw)
sudo apt install ufw
sudo ufw enable
sudo ufw allow from 192.168.0.0/24

# Mantener el sistema actualizado
sudo apt update && sudo apt upgrade -y
```

## Dependencias y Vulnerabilidades

| Dependencia | Versión | Notas |
|-------------|---------|-------|
| bcm2835 | 1.71 | Desde repositorio oficial |
| g++ | 10.x+ | Compilador estándar RPi OS |
| make | 4.x | Gestión de compilación |
| git | 2.x | Control de versiones |

Verificar vulnerabilidades conocidas:

```bash
# Escanear el sistema
sudo apt install lynis
sudo lynis audit system
```
