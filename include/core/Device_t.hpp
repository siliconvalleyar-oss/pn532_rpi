/**
 * @file Device_t.hpp
 * @brief Definición de la clase Device_t en el namespace Device.
 *
 * Esta cabecera declara la clase Device_t, que representa el dispositivo
 * PN532 conectado a una Raspberry Pi. Gestiona la inicialización de la
 * librería bcm2835, la comunicación con el lector NFC PN532 y la
 * visualización en una pantalla OLED SSD1306.
 */

#ifndef DEVICE_T_HPP
#define DEVICE_T_HPP

#include <memory>
#include <string>
#include <cstdint>

// Cabeceras del proyecto
#include "oled/SSD1306_OLED.hpp"

namespace Device {

/**
 * @brief Clase principal del dispositivo PN532.
 *
 * La clase Device_t encapsula toda la funcionalidad del lector NFC PN532
 * en una Raspberry Pi. Se encarga de:
 * - Inicializar la librería bcm2835 para el acceso a GPIO/SPI/I2C.
 * - Comunicarse con el módulo PN532 mediante SPI.
 * - Leer tarjetas NFC y extraer su UID.
 * - Mostrar información en la pantalla OLED SSD1306.
 *
 * La memoria se gestiona automáticamente mediante std::unique_ptr,
 * no se utilizan llamadas explícitas a new/delete en el código cliente.
 */
class Device_t {
public:
    /**
     * @brief Constructor por defecto.
     *
     * Inicializa los atributos internos del dispositivo. La inicialización
     * hardware (bcm2835 y OLED) se realiza en el método begin().
     */
    Device_t();

    /**
     * @brief Destructor virtual.
     *
     * Libera los recursos hardware (cierra bcm2835 y la pantalla OLED).
     */
    ~Device_t();

    /**
     * @brief Inicializa el hardware del dispositivo.
     *
     * Este método debe llamarse antes de run(). Inicializa:
     * - La librería bcm2835.
     * - El bus SPI para la comunicación con el PN532.
     * - La pantalla OLED SSD1306.
     *
     * @return true si la inicialización fue exitosa, false en caso contrario.
     */
    bool begin();

    /**
     * @brief Bucle principal del dispositivo.
     *
     * Contiene la lógica principal del programa. Lee continuamente tarjetas
     * NFC y muestra la información en la pantalla OLED. El bucle se ejecuta
     * hasta que se recibe una señal de interrupción (Ctrl+C) o se cumple
     * alguna condición de parada.
     */
    void run();

    /**
     * @brief Obtiene la versión del firmware/software del dispositivo.
     *
     * @return Una cadena con la versión en formato "MAJOR.MINOR.PATCH".
     */
    std::string getVersion() const;

    /**
     * @brief Envía un comando de configuración al PN532.
     *
     * @param command Puntero al buffer con el comando a enviar.
     * @param cmdLen Longitud del comando en bytes.
     * @param response Puntero al buffer donde se almacenará la respuesta.
     * @param respLen Longitud de la respuesta recibida.
     * @return true si el comando se envió y recibió correctamente.
     */
    bool sendCommand(const uint8_t* command, uint16_t cmdLen,
                     uint8_t* response, uint16_t& respLen);

    /**
     * @brief Lee el UID de una tarjeta NFC.
     *
     * @param uid Buffer donde se almacenará el UID (máximo 10 bytes).
     * @param uidLen Longitud del UID leído.
     * @return true si se leyó un UID correctamente.
     */
    bool readUID(uint8_t* uid, uint8_t& uidLen);

private:
    /**
     * @brief Inicializa el bus SPI para la comunicación con el PN532.
     *
     * Configura los pines GPIO y el bus SPI de la Raspberry Pi para
     * comunicarse con el módulo PN532.
     *
     * @return true si la inicialización SPI fue exitosa.
     */
    bool initSPI();

    /**
     * @brief Envía un byte por el bus SPI.
     *
     * @param byte El byte a enviar.
     * @return El byte recibido durante la transmisión.
     */
    uint8_t spiTransfer(uint8_t byte);

    /**
     * @brief Verifica la versión del firmware del PN532.
     *
     * Envía el comando de obtención de versión al PN532 y valida la respuesta.
     *
     * @return true si el PN532 respondió correctamente.
     */
    bool checkFirmwareVersion();

    std::unique_ptr<Display::SSD1306_OLED> m_display;  ///< Puntero a la pantalla OLED
    bool m_initialized;                       ///< Indicador de inicialización
    std::string m_version;                    ///< Versión del software
};

} // namespace Device

#endif // DEVICE_T_HPP
