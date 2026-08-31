# DIAGRAMS.md - Diagramas del Sistema

## Diagrama de Bloques de Hardware

```
┌──────────────────────────────────────────────────────┐
│                Raspberry Pi                          │
│                                                      │
│  GPIO ──────────────► PN532 NFC Reader               │
│    │  (SPI: MOSI, MISO, SCLK, SS, RST)               │
│    │                                                 │
│  GPIO ──────────────► OLED SSD1306 Display           │
│    │  (I2C: SDA, SCL)                                │
│                                                      │
└──────────────────────────────────────────────────────┘
```

## Diagrama de Secuencia

```
Usuario          main.cpp        Device_t      PN532(NFC)    OLED
   │                │               │               │        │
   │                │               │               │        │
   │            (inicia)            │               │        │
   │                │               │               │        │
   │                │         (make_unique)         │        │
   │                │               │               │        │
   │                │          begin()              │        │
   │                │               │               │        │
   │                │      bcm2835_init()           │        │
   │                │               │               │        │
   │                │       initSPI()│               │        │
   │                │               │────SPI────►    │        │
   │                │               │               │        │
   │                │  checkFirmware()              │        │
   │                │               │────SPI────►    │        │
   │                │               │◄───SPI─────    │        │
   │                │               │               │        │
   │                │   OLED.begin()│               │        │
   │                │               │               │      I2C
   │                │               │              │◄──I2C──│
   │                │               │               │        │
   │                │          run()                │        │
   │                │               │               │        │
   │                │    readUID() │               │        │
   │                │               │────SPI────►    │        │
   │                │               │◄───SPI─────    │        │
   │                │   display()   │               │        │
   │                │               │               │      I2C
   │                │               │              │◄──I2C──│
```

## Diagrama de Clases

```
┌──────────────────────────────────────────────────────┐
│                    Device_t                           │
├──────────────────────────────────────────────────────┤
│ - m_display: unique_ptr<SSD1306_OLED>                │
│ - m_initialized: bool                                │
│ - m_version: string                                  │
├──────────────────────────────────────────────────────┤
│ + begin(): bool                                      │
│ + run(): void                                        │
│ + getVersion(): string                               │
│ + sendCommand(cmd, len, resp, respLen): bool         │
│ + readUID(uid, uidLen): bool                         │
│ - initSPI(): bool                                    │
│ - spiTransfer(byte): uint8_t                         │
│ - checkFirmwareVersion(): bool                       │
└────────────────────────┬─────────────────────────────┘
                         │ usa
┌────────────────────────▼─────────────────────────────┐
│                    SSD1306_OLED                       │
├──────────────────────────────────────────────────────┤
│ - m_cursorCol: uint8_t                               │
│ - m_cursorPage: uint8_t                              │
├──────────────────────────────────────────────────────┤
│ + begin(): bool                                      │
│ + clearDisplay(): void                               │
│ + display(): void                                    │
│ + setCursor(col, page): void                         │
│ + write(c): void                                     │
│ + print(str): void                                   │
│ + println(str): void                                 │
│ + drawPixel(x, y, color): void                       │
│ + drawLine(x0,y0,x1,y1,color): void                  │
│ + drawRect(x,y,w,h,color): void                      │
│ + width(): uint8_t                                   │
│ + height(): uint8_t                                  │
├──────────────────────────────────────────────────────┤
│ - sendCommand(cmd): void                             │
│ - sendData(data): void                               │
└────────────────────────┬─────────────────────────────┘
                         │ hereda
┌────────────────────────▼─────────────────────────────┐
│                 SSD1306_OLED_Print                    │
├──────────────────────────────────────────────────────┤
│ + printf(format, ...): void                          │
│ + print(int16_t): void                               │
│ + print(uint16_t): void                              │
│ + print(int32_t): void                               │
│ + print(double): void                                │
│ + print(char): void                                  │
└──────────────────────────────────────────────────────┘
```

## Diagrama de Comunicación PN532

```
                    PN532 NFC Module
            ┌─────────────────────────┐
            │  UART/SPI/I2C Select    │
            │  (0x00 = Wakeup)        │
            └──────────┬─────────────┘
                       │
                  ┌────▼────┐
                  │  Reset  │◄── GPIO18 (RST)
                  └─────────┘
                       │
                  ┌────▼────┐
                  │ SAM     │
                  │ Config  │
                  └─────────┘
                       │
                  ┌────▼────┐
                  │ IN_LIST   │
                  │ PASSIVE   │
                  │ TARGET    │
                  └───────────┘
                       │
                  ┌────▼────┐
                  │  UID      │
                  │  Data     │
                  └───────────┘
```
