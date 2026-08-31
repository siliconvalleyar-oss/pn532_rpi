/**
 * @file SSD1306_OLED_font.hpp
 * @brief Definición de fuentes para la pantalla OLED SSD1306.
 *
 * Proporciona la definición de una fuente básica de 8x8 píxeles
 * para mostrar caracteres alfanuméricos en la pantalla OLED.
 */

#ifndef SSD1306_OLED_FONT_HPP
#define SSD1306_OLED_FONT_HPP

#include <cstdint>

namespace Display {

namespace Font {

    /**
     * @brief Fuente básica de 5x7 píxeles para caracteres ASCII.
     *
     * Cada carácter ocupa 5 columnas x 7 filas, almacenado como
     * un array de 5 bytes por carácter.
     */
    extern const uint8_t font5x7[][5];

    /**
     * @brief Altura de la fuente en píxeles.
     */
    static constexpr uint8_t FONT_HEIGHT = 7;

    /**
     * @brief Anchura de la fuente en píxeles.
     */
    static constexpr uint8_t FONT_WIDTH = 5;

    /**
     * @brief Obtiene el ancho de un carácter en la fuente.
     * @param c El carácter a consultar.
     * @return El ancho en píxeles.
     */
    uint8_t charWidth(char c);

} // namespace Font

} // namespace Display

#endif // SSD1306_OLED_FONT_HPP
