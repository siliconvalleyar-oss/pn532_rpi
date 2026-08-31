/**
 * @file SSD1306_OLED.cpp
 * @brief Implementación de la clase SSD1306_OLED.
 *
 * Contiene la inicialización del hardware I2C, el control del buffer
 * de pantalla y las operaciones básicas de dibujo.
 */

#include "oled/SSD1306_OLED.hpp"
#include "oled/SSD1306_OLED_font.hpp"

#include <bcm2835.h>
#include <cstring>
#include <cstdio>
#include <cstdlib>

namespace Display {

// Dirección I2C del SSD1306 (7 bits)
static constexpr uint8_t SSD1306_I2C_ADDRESS = 0x3C;

// Comandos del SSD1306 ( datasheet )
static constexpr uint8_t CMD_SET_CONTRAST        = 0x81;
static constexpr uint8_t CMD_DISPLAY_ALL_ON      = 0xA4;
static constexpr uint8_t CMD_NORMAL_DISPLAY      = 0xA6;
static constexpr uint8_t CMD_DISPLAY_OFF         = 0xAE;
static constexpr uint8_t CMD_DISPLAY_ON          = 0xAF;
static constexpr uint8_t CMD_SET_START_LINE      = 0x40;
static constexpr uint8_t CMD_SET_SEGMENT_REMAP   = 0xA0;
static constexpr uint8_t CMD_COM_SCAN_DEC        = 0xC8;
static constexpr uint8_t CMD_SET_CHARGE_PUMP     = 0x8D;
static constexpr uint8_t CMD_SET_PAGE_ADDR       = 0xB0;
static constexpr uint8_t CMD_SET_LOW_COLUMN      = 0x00;
static constexpr uint8_t CMD_SET_HIGH_COLUMN     = 0x10;
static constexpr uint8_t CMD_SET_DISPLAY_CLOCK   = 0xD5;
static constexpr uint8_t CMD_SET_MULTIPLEX       = 0xA8;
static constexpr uint8_t CMD_SET_VCOMH           = 0xDB;
static constexpr uint8_t CMD_SET_COMPINS         = 0xDA;
static constexpr uint8_t CMD_SET_MEM_ADDR_MODE   = 0x20;

// Buffer de pantalla completa (128 x 64 / 8 = 1024 bytes)
static uint8_t displayBuffer[SSD1306_OLED::OLED_WIDTH * SSD1306_OLED::OLED_HEIGHT / 8];

SSD1306_OLED::SSD1306_OLED()
    : m_cursorCol(0),
      m_cursorPage(0) {
    // Inicializar buffer a ceros (pantalla apagada)
    memset(displayBuffer, 0, sizeof(displayBuffer));
}

SSD1306_OLED::~SSD1306_OLED() {
    // Apagar el display al destruir el objeto
    sendCommand(CMD_DISPLAY_OFF);
}

bool SSD1306_OLED::begin() {
    // Nota: Se asume que bcm2835_init() ya fue llamado por Device_t antes.
    // Solo configuramos la comunicación I2C a 400 kHz.

    // Configurar velocidad I2C a 400 kHz
    bcm2835_i2c_set_baudrate(400000);
    bcm2835_i2c_set_slave_address(SSD1306_I2C_ADDRESS);

    // Secuencia de inicialización del SSD1306
    sendCommand(CMD_DISPLAY_OFF);                  // Apagar display durante configuración
    sendCommand(CMD_SET_DISPLAY_CLOCK);            // Divisor de reloj del display
    sendCommand(0x80);                             // Ratio de oscilador
    sendCommand(CMD_SET_MULTIPLEX);                // Ratio de multiplexado
    sendCommand(0x3F);                             // 1/64 división
    sendCommand(CMD_SET_VCOMH);                    // Nivel de VCOMH
    sendCommand(0x20);                             // 0x20 = 0.77 * Vcc
    sendCommand(CMD_SET_COMPINS);                  // Configuración de pines COM
    sendCommand(0x12);                             // Alto hardware, ajuste interno
    sendCommand(CMD_SET_CHARGE_PUMP);              // Bomba de carga
    sendCommand(0x14);                             // Habilitar bomba de carga
    sendCommand(CMD_SET_CONTRAST);                 // Contraste
    sendCommand(0xCF);                             // Contraste máximo
    sendCommand(CMD_DISPLAY_ALL_ON);               // Salida sigue al contenido de RAM
    sendCommand(CMD_NORMAL_DISPLAY);               // Modo normal (no invertido)
    sendCommand(CMD_SET_START_LINE | 0x00);        // Línea de inicio 0
    sendCommand(CMD_SET_SEGMENT_REMAP | 0x01);     // Remapear segmento
    sendCommand(CMD_COM_SCAN_DEC);                 // Barrido descendente COM
    sendCommand(CMD_SET_MEM_ADDR_MODE);            // Modo de direccionamiento
    sendCommand(0x00);                             // Modo página (horizontal)
    sendCommand(CMD_DISPLAY_ON);                   // Encender display

    // Limpiar buffer y actualizar
    clearDisplay();

    return true;
}

void SSD1306_OLED::clearDisplay() {
    // Limpiar el buffer de pantalla
    memset(displayBuffer, 0, sizeof(displayBuffer));
    m_cursorCol = 0;
    m_cursorPage = 0;
}

void SSD1306_OLED::display() {
    // Enviar todo el buffer al display página por página
    for (uint8_t page = 0; page < OLED_PAGES; page++) {
        // Establecer dirección de página
        sendCommand(CMD_SET_PAGE_ADDR | page);

        // Establecer dirección de columna (baja y alta)
        sendCommand(CMD_SET_LOW_COLUMN | 0);   // Columna baja: 0
        sendCommand(CMD_SET_HIGH_COLUMN | 0);  // Columna alta: 0

        // Enviar los 128 bytes de esta página
        for (uint8_t col = 0; col < OLED_WIDTH; col++) {
            sendData(displayBuffer[page * OLED_WIDTH + col]);
        }
    }
}

void SSD1306_OLED::setCursor(uint8_t col, uint8_t page) {
    if (col >= OLED_WIDTH) col = 0;
    if (page >= OLED_PAGES) page = 0;
    m_cursorCol = col;
    m_cursorPage = page;
}

void SSD1306_OLED::write(char c) {
    if (c == '\n') {
        // Ir a la siguiente línea
        m_cursorCol = 0;
        m_cursorPage++;
        if (m_cursorPage >= OLED_PAGES) {
            m_cursorPage = OLED_PAGES - 1;
            // Desplazar el buffer hacia arriba una página
            memmove(displayBuffer, displayBuffer + OLED_WIDTH,
                    sizeof(displayBuffer) - OLED_WIDTH);
            memset(displayBuffer + sizeof(displayBuffer) - OLED_WIDTH, 0, OLED_WIDTH);
        }
        return;
    }

    if (c == '\r') {
        m_cursorCol = 0;
        return;
    }

    // Dibujar el carácter usando la fuente 5x7
    if (c >= 32 && c <= 126) {
        uint8_t fontIndex = c - 32;
        for (uint8_t i = 0; i < Font::FONT_WIDTH; i++) {
            if (m_cursorCol < OLED_WIDTH) {
                displayBuffer[m_cursorPage * OLED_WIDTH + m_cursorCol] =
                    Font::font5x7[fontIndex][i];
                m_cursorCol++;
            }
        }
        // Espacio entre caracteres
        if (m_cursorCol < OLED_WIDTH) {
            displayBuffer[m_cursorPage * OLED_WIDTH + m_cursorCol] = 0;
            m_cursorCol++;
        }
    }
}

void SSD1306_OLED::print(const char* str) {
    if (str == nullptr) return;
    while (*str) {
        write(*str++);
    }
}

void SSD1306_OLED::println(const char* str) {
    print(str);
    write('\n');
}

void SSD1306_OLED::drawPixel(int16_t x, int16_t y, bool color) {
    if (x < 0 || x >= OLED_WIDTH || y < 0 || y >= OLED_HEIGHT) return;

    uint8_t page = y / 8;
    uint8_t bit = y % 8;
    uint16_t index = page * OLED_WIDTH + x;

    if (color) {
        displayBuffer[index] |= (1 << bit);
    } else {
        displayBuffer[index] &= ~(1 << bit);
    }
}

void SSD1306_OLED::drawLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1, bool color) {
    // Algoritmo de línea de Bresenham
    int16_t dx = abs(x1 - x0);
    int16_t dy = abs(y1 - y0);
    int16_t sx = (x0 < x1) ? 1 : -1;
    int16_t sy = (y0 < y1) ? 1 : -1;
    int16_t err = dx - dy;

    int16_t x = x0;
    int16_t y = y0;

    while (true) {
        drawPixel(x, y, color);
        if (x == x1 && y == y1) break;

        int16_t e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x += sx;
        }
        if (e2 < dx) {
            err += dx;
            y += sy;
        }
    }
}

void SSD1306_OLED::drawRect(int16_t x, int16_t y, int16_t w, int16_t h, bool color) {
    drawLine(x, y, x + w - 1, y, color);               // Línea superior
    drawLine(x, y + h - 1, x + w - 1, y + h - 1, color); // Línea inferior
    drawLine(x, y, x, y + h - 1, color);               // Línea izquierda
    drawLine(x + w - 1, y, x + w - 1, y + h - 1, color); // Línea derecha
}

uint8_t SSD1306_OLED::width() const {
    return OLED_WIDTH;
}

uint8_t SSD1306_OLED::height() const {
    return OLED_HEIGHT;
}

void SSD1306_OLED::sendCommand(uint8_t cmd) {
    char buffer[2];
    buffer[0] = 0x00;  // Co = 0, D/C = 0 (modo comando)
    buffer[1] = cmd;

    bcm2835_i2c_write(buffer, 2);
}

void SSD1306_OLED::sendData(uint8_t data) {
    char buffer[2];
    buffer[0] = 0x40;  // Co = 0, D/C = 1 (modo datos)
    buffer[1] = data;

    bcm2835_i2c_write(buffer, 2);
}

} // namespace Display
