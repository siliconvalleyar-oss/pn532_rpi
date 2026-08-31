/**
 * @file SSD1306_OLED_graphics.hpp
 * @brief Funciones de gráficos para la pantalla OLED SSD1306.
 *
 * Declara funciones auxiliares para operaciones gráficas avanzadas
 * como dibujo de círculos, triángulos y relleno de áreas.
 */

#ifndef SSD1306_OLED_GRAPHICS_HPP
#define SSD1306_OLED_GRAPHICS_HPP

#include <cstdint>

namespace Display {

namespace Graphics {

    /**
     * @brief Dibuja un círculo en el buffer de la pantalla.
     *
     * @param x Center X coordinate.
     * @param y Center Y coordinate.
     * @param radius Radio del círculo en píxeles.
     * @param color true para píxeles encendidos, false para apagados.
     */
    void drawCircle(int16_t x, int16_t y, int16_t radius, bool color);

    /**
     * @brief Dibuja un triángulo.
     *
     * @param x0 Coordenada X del primer vértice.
     * @param y0 Coordenada Y del primer vértice.
     * @param x1 Coordenada X del segundo vértice.
     * @param y1 Coordenada Y del segundo vértice.
     * @param x2 Coordenada X del tercer vértice.
     * @param y2 Coordenada Y del tercer vértice.
     * @param color true para píxeles encendidos, false para apagados.
     */
    void drawTriangle(int16_t x0, int16_t y0,
                      int16_t x1, int16_t y1,
                      int16_t x2, int16_t y2,
                      bool color);

} // namespace Graphics

} // namespace Display

#endif // SSD1306_OLED_GRAPHICS_HPP
