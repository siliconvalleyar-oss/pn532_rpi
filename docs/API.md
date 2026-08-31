# API.md - Documentación de la API

## Introducción

La API del proyecto PN532 NFC Reader está organizada en dos espacios de
nombres principales: `Device` (núcleo del lector) y `Display` (pantalla OLED).

## Namespace Device

### Clase `Device_t`

Clase principal que gestiona el lector NFC PN532.

#### Constructor / Destructor

- `Device_t()` — Constructor por defecto. Inicializa atributos internos.
- `~Device_t()` — Destructor virtual. Cierra bcm2835 y recursos SPI/I2C.

#### Métodos Públicos

| Método | Parámetros | Retorno | Descripción |
|--------|-----------|---------|-------------|
| `begin()` | — | `bool` | Inicializa bcm2835, SPI, PN532 y OLED. |
| `run()` | — | `void` | Bucle principal de lectura NFC. |
| `getVersion()` | — | `std::string` | Devuelve la versión del software. |
| `sendCommand()` | `const uint8_t* cmd, uint16_t cmdLen, uint8_t* resp, uint16_t& respLen` | `bool` | Envía comando al PN532 por SPI. |
| `readUID()` | `uint8_t* uid, uint8_t& uidLen` | `bool` | Lee el UID de una tarjeta NFC. |

#### Atributos Privados

| Atributo | Tipo | Descripción |
|----------|------|-------------|
| `m_display` | `std::unique_ptr<SSD1306_OLED>` | Puntero a pantalla OLED. |
| `m_initialized` | `bool` | Indicador de inicialización. |
| `m_version` | `std::string` | Versión de la aplicación. |

## Namespace Display

### Clase `SSD1306_OLED`

Controla la pantalla OLED SSD1306 (128×64 píxeles) vía I2C.

#### Métodos

| Método | Parámetros | Retorno | Descripción |
|--------|-----------|---------|-------------|
| `begin()` | — | `bool` | Inicializa el display. |
| `clearDisplay()` | — | `void` | Borra el buffer de pantalla. |
| `display()` | — | `void` |Actualiza el display físico. |
| `setCursor(col, page)` | `uint8_t, uint8_t` | `void` | Posiciona el cursor. |
| `write(c)` | `char` | `void` | Escribe un carácter. |
| `print(str)` | `const char*` | `void` | Escribe una cadena. |
| `println(str)` | `const char*` | `void` | Escribe cadena + salto de línea. |
| `drawPixel(x, y, color)` | `int16_t, int16_t, bool` | `void` | Dibuja un píxel. |
| `drawLine(x0, y0, x1, y1, color)` | `int16_t×4, bool` | `void` | Dibuja una línea (Bresenham). |
| `drawRect(x, y, w, h, color)` | `int16_t×4, bool` | `void` | Dibuja un rectángulo. |
| `width()` | — | `uint8_t` | Devuelve ancho (128). |
| `height()` | — | `uint8_t` | Devuelve alto (64). |

### Clase `SSD1306_OLED_Print` (hereda SSD1306_OLED)

Añade métodos de impresión formateada.

| Método | Parámetros | Retorno | Descripción |
|--------|-----------|---------|-------------|
| `printf(format, ...)` | `const char*, ...` | `void` | Imprime con formato estilo printf. |
| `print(int16_t)` | `int16_t` | `void` | Imprime número entero con signo. |
| `print(uint16_t)` | `uint16_t` | `void` | Imprime número entero sin signo. |
| `print(int32_t)` | `int32_t` | `void` | Imprime número largo. |
| `print(double)` | `double` | `void` | Imprime número decimal. |
| `print(char)` | `char` | `void` | Imprime un carácter. |

## Namespace Display::Font

Proporciona la fuente de caracteres 5×7.

| Elemento | Tipo | Descripción |
|----------|------|-------------|
| `font5x7` | `const uint8_t[][]` | Tabla de caracteres ASCII 32-126. |
| `FONT_HEIGHT` | `constexpr uint8_t` | Altura: 7 píxeles. |
| `FONT_WIDTH` | `constexpr uint8_t` | Anchura: 5 píxeles. |
| `charWidth(c)` | `uint8_t` | Devuelve anchura de un carácter. |
