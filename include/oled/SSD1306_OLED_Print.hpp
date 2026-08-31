/**
 * @file SSD1306_OLED_Print.hpp
 * @brief Clase de utilidad para imprimir texto formateado en la OLED.
 *
 * Proporciona una interfaz similar a Print de Arduino para facilitar
 * la salida de texto formateado en la pantalla OLED SSD1306.
 */

#ifndef SSD1306_OLED_PRINT_HPP
#define SSD1306_OLED_PRINT_HPP

#include "oled/SSD1306_OLED.hpp"
#include <cstdio>
#include <cstdint>

namespace Display {

/**
 * @brief Clase para imprimir texto formateado en pantallas OLED.
 *
 * Esta clase extiende las capacidades de SSD1306_OLED añadiendo
 * métodos de impresión con formato, similar a printf.
 */
class SSD1306_OLED_Print : public SSD1306_OLED {
public:
    /**
     * @brief Imprime una cadena formateada.
     *
     * @param format La cadena de formato (estilo printf).
     * @param ... Argumentos variables para el formato.
     */
    void printf(const char* format, ...);

    // Traer los métodos de la clase padre al alcance de esta clase
    using SSD1306_OLED::print;
    using SSD1306_OLED::println;

    /**
     * @brief Imprime un número entero con signo.
     *
     * @param value El valor a imprmir.
     */
    void print(int16_t value);

    /**
     * @brief Imprime un número entero sin signo.
     *
     * @param value El valor a imprimir.
     */
    void print(uint16_t value);

    /**
     * @brief Imprime un número entero largo.
     *
     * @param value El valor a imprimir.
     */
    void print(int32_t value);

    /**
     * @brief Imprime un número de punto flotante.
     *
     * @param value El valor a imprimir.
     */
    void print(double value);

    /**
     * @brief Imprime un carácter.
     *
     * @param c El carácter a imprimir.
     */
    void print(char c);

private:
    char m_buffer[128];  ///< Buffer interno para formateo
};

} // namespace Display

#endif // SSD1306_OLED_PRINT_HPP
