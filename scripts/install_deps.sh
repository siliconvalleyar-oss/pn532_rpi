#!/bin/bash
# ============================================================
# install_deps.sh - Script de instalación de dependencias
# Proyecto: PN532 NFC Reader para Raspberry Pi
# ============================================================
# Este script instala todas las dependencias necesarias para
# compilar y ejecutar el proyecto PN532 NFC Reader.
# Compatible con Raspberry Pi OS de 32 y 64 bits.
# ============================================================

set -e

echo "========================================"
echo "Instalador de dependencias PN532 NFC Reader"
echo "========================================"

# Detectar arquitectura
ARCH=$(uname -m)
echo "Arquitectura detectada: $ARCH"

case "$ARCH" in
    armv7l|armv6l)
        echo "Sistema de 32 bits detectado (Raspberry Pi OS 32-bit)"
        ARCH_TYPE="32-bit"
        ;;
    aarch64|arm64)
        echo "Sistema de 64 bits detectado (Raspberry Pi OS 64-bit)"
        ARCH_TYPE="64-bit"
        ;;
    *)
        echo "Advertencia: Arquitectura no reconocida ($ARCH)"
        echo "Continuando con la instalación de paquetes estándar..."
        ARCH_TYPE="unknown"
        ;;
esac

# Verificar si se está ejecutando como root
if [ "$(id -u)" -ne 0 ]; then
    echo "Este script requiere permisos de superusuario."
    echo "Ejecuta con: sudo $0"
    exit 1
fi

# Actualizar repositorios de paquetes
echo ""
echo "[1/5] Actualizando repositorios de paquetes..."
apt-get update -qq

# Instalar herramientas de compilación básicas
echo ""
echo "[2/5] Instalando herramientas de compilación..."
apt-get install -y -qq \
    g++ \
    gcc \
    make \
    build-essential \
    git

# Instalar bcm2835 desde el repositorio oficial
echo ""
echo "[3/5] Instalando la librería bcm2835..."

# Verificar si bcm2835 ya está instalada
if pkg-config --exists bcm2835 2>/dev/null; then
    echo "bcm2835 ya está instalada."
else
    # Descargar y compilar bcm2835 desde el sitio oficial
    BCM2835_VERSION="1.71"
    BCM2835_URL="http://www.airspayce.com/mikem/bcm2835/bcm2835-${BCM2835_VERSION}.tar.gz"
    TEMP_DIR=$(mktemp -d)

    echo "Descargando bcm2835 ${BCM2835_VERSION}..."
    wget -q "$BCM2835_URL" -O "${TEMP_DIR}/bcm2835.tar.gz"

    echo "Extrayendo y compilando..."
    tar xzf "${TEMP_DIR}/bcm2835.tar.gz" -C "$TEMP_DIR"
    cd "${TEMP_DIR}/bcm2835-${BCM2835_VERSION}"
    ./configure
    make
    make install
    ldconfig

    # Limpiar archivos temporales
    cd /
    rm -rf "$TEMP_DIR"

    echo "bcm2835 instalada correctamente."
fi

# Instalar librerías adicionales (I2C, SPI)
echo ""
echo "[4/5] Instalando librerías I2C y SPI..."
apt-get install -y -qq \
    i2c-tools \
    python3-smbus

# Instalar GitHub CLI (opcional)
echo ""
echo "[5/5] Verificando GitHub CLI (opcional)..."
if command -v gh &> /dev/null; then
    echo "GitHub CLI ya está instalado."
else
    echo "GitHub CLI no encontrado. Instalándolo..."
    type -p curl >/dev/null
    apt-get install -y -qq gnupg
    curl -fsSL https://cli.github.com/packages/githubcli-archive-keyring.gpg | \
        dd of=/usr/share/keyrings/githubcli-archive-keyring.gpg
    echo "deb [arch=$(dpkg --print-architecture) signed-by=/usr/share/keyrings/githubcli-archive-keyring.gpg] \
        https://cli.github.com/packages stable main" | \
        tee /etc/apt/sources.list.d/github-cli.list > /dev/null
    apt-get update -qq
    apt-get install -y -qq gh
fi

# Verificar e instalar g++ si falta
echo ""
echo "Verificando compilador..."
if ! command -v g++ &> /dev/null; then
    apt-get install -y -qq g++
fi

echo ""
echo "========================================"
echo "Instalación completada exitosamente."
echo "Arquitectura: $ARCH_TYPE ($ARCH)"
echo ""
echo "Para compilar el proyecto:"
echo "  cd $(pwd)"
echo "  make"
echo ""
echo "Para ejecutar:"
echo "  ./bin/App"
echo "========================================"
