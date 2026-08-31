/**
 * @file Device_t.cpp
 * @brief Implementación de la clase Device_t.
 *
 * Este archivo contiene la implementación de la clase Device_t,
 * que gestiona el lector NFC PN532 y la pantalla OLED en una Raspberry Pi.
 */

#include "core/Device_t.hpp"

#include <bcm2835.h>
#include <cstdio>
#include <cstring>
#include <chrono>
#include <thread>

namespace Device {

// Definición de pines GPIO para la comunicación con el PN532
static constexpr uint8_t PN532_SS_PIN = RPI_V2_GPIO_P1_24;   ///< Pin SS (chip select)
static constexpr uint8_t PN532_RST_PIN = RPI_V2_GPIO_P1_12;  ///< Pin de reset (GPIO18)

// Comandos del PN532 (según datasheet)
static constexpr uint8_t PN532_CMD_GETFIRMWAREVERSION = 0x02;  ///< Comando get firmware version
static constexpr uint8_t PN532_CMD_SAMCONFIGURATION = 0x10;   ///< Comando SAM configuration
static constexpr uint8_t PN532_CMD_INLISTPASSIVETARGET  = 0x4A; ///< Comando IN_LIST_PASSIVE_TARGET

// Tamaño máximo de buffers de comunicación
static constexpr uint16_t PN532_MAX_BUFFER = 64;

Device_t::Device_t()
    : m_display(nullptr),
      m_initialized(false) {
    // La versión se define en tiempo de compilación mediante -DVERSION="..."
#ifdef VERSION
    m_version = VERSION;
#else
    m_version = "0.0.0";
#endif
}

Device_t::~Device_t() {
    // La pantalla OLED se destruye automáticamente al salir del ámbito
    if (m_initialized) {
        bcm2835_spi_end();
        bcm2835_close();
    }
}

bool Device_t::begin() {
    // Inicializar la librería bcm2835
    if (!bcm2835_init(0, 0)) {  // 0 = don't use internal clock, 0 = don't use real-time debug
        return false;
    }

    // Inicializar el bus SPI
    if (!initSPI()) {
        bcm2835_close();
        return false;
    }

    // Configurar pin de reset del PN532
    bcm2835_gpio_fsel(PN532_RST_PIN, BCM2835_GPIO_FSEL_OUTP);
    bcm2835_gpio_write(PN532_RST_PIN, HIGH);

    // Inicializar pantalla OLED
    m_display = std::make_unique<Display::SSD1306_OLED>();
    if (!m_display->begin()) {
        return false;
    }

    m_initialized = true;

    // Verificar la versión del firmware del PN532
    if (!checkFirmwareVersion()) {
        m_display->println("PN532 not found");
        m_display->display();
        return false;
    }

    // Configurar el SAM del PN532 para lectura de tarjetas
    uint8_t samConfig[] = {0x01, 0x00, 0x00, 0x00, 0x00};

    // Enviar comando de configuración del SAM
    // (simplificado - en producción se usan paquetes TLV completos)
    bcm2835_spi_begin();
    bcm2835_gpio_write(PN532_SS_PIN, LOW);

    // Enviar comando SAM
    for (uint16_t i = 0; i < sizeof(samConfig); i++) {
        spiTransfer(samConfig[i]);
    }

    bcm2835_gpio_write(PN532_SS_PIN, HIGH);
    bcm2835_spi_end();

    // Mostrar mensaje de inicio en la OLED
    m_display->clearDisplay();
    m_display->setCursor(0, 0);
    m_display->println("PN532 NFC Reader");
    m_display->print("v");
    m_display->println(m_version.c_str());
    m_display->display();

    return true;
}

void Device_t::run() {
    if (!m_initialized) {
        if (!begin()) {
            printf("Error: No se pudo inicializar el dispositivo\n");
            return;
        }
    }

    printf("App v%s\n", m_version.c_str());
    printf("Lector NFC PN532 iniciado. Presiona Ctrl+C para salir.\n");

    // Bucle principal de lectura de tarjetas NFC
    while (true) {
        uint8_t uid[10] = {0};
        uint8_t uidLen = 0;

        if (readUID(uid, uidLen)) {
            // Mostrar UID en consola
            printf("Tarjeta NFC detectada - UID: ");
            for (uint8_t i = 0; i < uidLen; i++) {
                printf("%02X", uid[i]);
                if (i < uidLen - 1) printf(" ");
            }
            printf("\n");

            // Mostrar información en la OLED
            m_display->clearDisplay();
            m_display->setCursor(0, 0);
            m_display->println("NFC Card Detected");
            m_display->print("UID: ");
            for (uint8_t i = 0; i < uidLen; i++) {
                char hex[3];
                snprintf(hex, sizeof(hex), "%02X", uid[i]);
                m_display->print(hex);
            }
            m_display->display();
        }

        // Pequeña pausa para evitar saturar el bus SPI
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
}

std::string Device_t::getVersion() const {
    return m_version;
}

bool Device_t::sendCommand(const uint8_t* command, uint16_t cmdLen,
                           uint8_t* response, uint16_t& respLen) {
    if (!m_initialized || command == nullptr || response == nullptr) {
        return false;
    }

    bcm2835_spi_begin();
    bcm2835_gpio_write(PN532_SS_PIN, LOW);

    // Enviar cada byte del comando
    for (uint16_t i = 0; i < cmdLen; i++) {
        response[i] = spiTransfer(command[i]);
    }

    bcm2835_gpio_write(PN532_SS_PIN, HIGH);
    bcm2835_spi_end();

    respLen = cmdLen;
    return true;
}

bool Device_t::readUID(uint8_t* uid, uint8_t& uidLen) {
    if (!m_initialized) {
        return false;
    }

    // Construir comando IN_LIST_PASSIVE_TARGET
    uint8_t cmd[PN532_MAX_BUFFER] = {0};
    cmd[0] = PN532_CMD_INLISTPASSIVETARGET;
    cmd[1] = 0x01;  // Máximo 1 objetivo
    cmd[2] = 0x00;  // Tipo de tarjeta: 106 kbit/s tipo A

    uint8_t response[PN532_MAX_BUFFER] = {0};
    uint16_t respLen = 0;

    if (!sendCommand(cmd, 3, response, respLen)) {
        return false;
    }

    // Procesar respuesta del PN532
    // El formato de respuesta incluye: número de objetivos, UID y SAK
    // La posición exacta depende del firmware
    if (respLen >= 7 && response[0] == 0x01) {
        uidLen = response[5];  // Longitud del UID
        if (uidLen > 10) uidLen = 10;

        memcpy(uid, &response[6], uidLen);
        return uidLen > 0;
    }

    return false;
}

bool Device_t::initSPI() {
    // Iniciar bcm2835 SPI
    if (!bcm2835_spi_begin()) {
        return false;
    }

    // Configurar el bus SPI
    // - Clock 1 MHz (PN532 soporta hasta 5 MHz en SPI, pero usamos 1 MHz por seguridad)
    // - Polarity 0, Phase 0 (modo 0)
    // - Canal 0 (CE0)
    bcm2835_spi_setBitOrder(BCM2835_SPI_BIT_ORDER_MSPI_FIRST);
    bcm2835_spi_setClockDivider(BCM2835_SPI_CLOCK_DIVIDER_256);  // ~1 MHz en Pi 4
    bcm2835_spi_setDataMode(BCM2835_SPI_MODE0);
    bcm2835_spi_chipSelect(BCM2835_SPI_CS0);
    bcm2835_spi_setChipSelectPolarity(BCM2835_SPI_CS0, LOW);

    return true;
}

uint8_t Device_t::spiTransfer(uint8_t byte) {
    return bcm2835_spi_transfer(byte);
}

bool Device_t::checkFirmwareVersion() {
    // Construir comando de obtención de versión del firmware
    uint8_t cmd[PN532_MAX_BUFFER] = {0};
    cmd[0] = PN532_CMD_GETFIRMWAREVERSION;

    uint8_t response[PN532_MAX_BUFFER] = {0};
    uint16_t respLen = 0;

    if (!sendCommand(cmd, 1, response, respLen)) {
        return false;
    }

    // Verificar que la respuesta contiene los caracteres "PN5"
    // (indicador de que el PN532 respondió correctamente)
    if (respLen >= 4 && response[1] == 'P' && response[2] == 'N' && response[3] == '5') {
        printf("PN532 detectado - Firmware: %c.%c\n", response[4], response[5]);
        return true;
    }

    return false;
}

} // namespace Device
