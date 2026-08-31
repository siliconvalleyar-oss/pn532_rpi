/**
 * @file SSD1306_OLED_Print.cpp
 * @brief Implementación de la clase SSD1306_OLED_Print.
 *
 * Proporciona métodos de impresión con formato, similar a printf,
 * para la pantalla OLED SSD1306.
 */

#include "oled/SSD1306_OLED_Print.hpp"

#include <cstdarg>
#include <cstdio>

namespace Display {

void SSD1306_OLED_Print::printf(const char* format, ...) {
    va_list args;
    va_start(args, format);

    // Formatear en el buffer interno
    vsnprintf(m_buffer, sizeof(m_buffer), format, args);

    // Escribir el buffer formateado en la pantalla
    print(m_buffer);

    va_end(args);
}

void SSD1306_OLED_Print::print(int16_t value) {
    char buffer[16];
    snprintf(buffer, sizeof(buffer), "%d", value);
    SSD1306_OLED::print(buffer);
}

void SSD1306_OLED_Print::print(uint16_t value) {
    char buffer[16];
    snprintf(buffer, sizeof(buffer), "%u", value);
    SSD1306_OLED::print(buffer);
}

void SSD1306_OLED_Print::print(int32_t value) {
    char buffer[16];
    snprintf(buffer, sizeof(buffer), "%ld", (long)value);
    SSD1306_OLED::print(buffer);
}

void SSD1306_OLED_Print::print(double value) {
    char buffer[16];
    snprintf(buffer, sizeof(buffer), "%.2f", value);
    SSD1306_OLED::print(buffer);
}

void SSD1306_OLED_Print::print(char c) {
    SSD1306_OLED::write(c);
}

} // namespace Display
