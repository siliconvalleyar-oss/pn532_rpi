/**
 * @file SSD1306_OLED.hpp
 * @brief Clase principal para el control de pantalla OLED SSD1306.
 *
 * Proporciona una interfaz para inicializar y dibujar en pantallas
 * OLED basadas en el controlador SSD1306 (128x64 píxeles) mediante
 * comunicación I2C usando la librería bcm2835.
 */

#ifndef SSD1306_OLED_HPP
#define SSD1306_OLED_HPP

#include <bcm2835.h>
#include <cstdint>
#include <string>

namespace Display {

/**
 * @brief Clase para controlar una pantalla OLED SSD1306.
 *
 * Esta clase encapsula el control básico de una pantalla OLED SSD1306,
 * permitiendo operaciones como limpiar la pantalla, dibujar píxeles,
 * escribir texto y actualizar el display.
 */
class SSD1306_OLED {
public:
    /**
     * @brief Constructor por defecto.
     *
     * Inicializa los atributos internos. El display debe ser inicializado
     * llamando a begin() antes de usarlo.
     */
    SSD1306_OLED();

    /**
     * @brief Destructor.
     *
     * Cierra la comunicación I2C con la pantalla.
     */
    ~SSD1306_OLED();

    /**
     * @brief Inicializa la pantalla OLED.
     *
     * Configura la comunicación I2C y envía la secuencia de inicialización
     * al controlador SSD1306.
     *
     * @return true si la inicialización fue exitosa.
     */
    bool begin();

    /**
     * @brief Borra todo el contenido del display.
     */
    void clearDisplay();

    /**
     * @brief Actualiza físicamente el display con el buffer interno.
     */
    void display();

    /**
     * @brief Establece el cursor en una posición específica.
     *
     * @param col Columna (0-127).
     * @param page Página (0-7, cada página tiene 8 filas).
     */
    void setCursor(uint8_t col, uint8_t page);

    /**
     * @brief Escribe un carácter en la posición actual del cursor.
     *
     * @param c El carácter a escribir.
     */
    void write(char c);

    /**
     * @brief Escribe una cadena de texto en la posición actual.
     *
     * @param str La cadena a escribir.
     */
    void print(const char* str);

    /**
     * @brief Escribe una cadena con salto de línea.
     *
     * @param str La cadena a escribir.
     */
    void println(const char* str);

    /**
     * @brief Dibuja un píxel en la posición especificada.
     *
     * @param x Coordenada X (0-127).
     * @param y Coordenada Y (0-63).
     * @param color true para encendido, false para apagado.
     */
    void drawPixel(int16_t x, int16_t y, bool color);

    /**
     * @brief Dibuja una línea recta entre dos puntos.
     *
     * @param x0 Coordenada X inicial.
     * @param y0 Coordenada Y inicial.
     * @param x1 Coordenada X final.
     * @param y1 Coordenada Y final.
     * @param color true para encendido, false para apagado.
     */
    void drawLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1, bool color);

    /**
     * @brief Dibuja un rectángulo.
     *
     * @param x Coordenada X del origen.
     * @param y Coordenada Y del origen.
     * @param w Ancho del rectángulo.
     * @param h Alto del rectángulo.
     * @param color true para encendido, false para apagado.
     */
    void drawRect(int16_t x, int16_t y, int16_t w, int16_t h, bool color);

    /**
     * @brief Obtiene el ancho del display.
     * @return Ancho en píxeles (128).
     */
    uint8_t width() const;

    /**
     * @brief Obtiene el alto del display.
     * @return Alto en píxeles (64).
     */
    uint8_t height() const;

    /** Dimensiones del display en píxeles */
    static constexpr uint8_t OLED_WIDTH = 128;   ///< Ancho del display
    static constexpr uint8_t OLED_HEIGHT = 64;   ///< Alto del display
    static constexpr uint8_t OLED_PAGES = 8;     ///< Número de páginas (64/8)

private:
    /**
     * @brief Envía un comando al SSD1306.
     * @param cmd El comando a enviar.
     */
    void sendCommand(uint8_t cmd);

    /**
     * @brief Envía un comando de datos al SSD1306.
     * @param data El dato a enviar.
     */
    void sendData(uint8_t data);

    uint8_t m_cursorCol;    ///< Posición de columna del cursor
    uint8_t m_cursorPage;   ///< Posición de página del cursor
};

} // namespace Display

#endif // SSD1306_OLED_HPP
