# LEARNINGS.md - Aprendizajes del Proyecto

## Introducción

Este archivo documenta las lecciones aprendidas durante el desarrollo
del proyecto PN532 NFC Reader, incluyendo decisiones de diseño,
problemas encontrados y soluciones aplicadas.

## Aprendizajes Técnicos

### 1. Gestión de Memoria en Sistemas Embebidos

- **Problema**: Las Raspberry Pis tienen recursos limitados (RAM, stack).
- **Solución**: Usar `std::unique_ptr` y buffers estáticos en lugar de
  memoria dinámica. Esto evita fugas de memoria y fragmentación.
- **Lección**: En sistemas embebidos, siempre prefirir memoria estática
  o stack sobre heap.

### 2. Compatibilidad 32/64 bits

- **Problema**: Los tipos de datos `int` y `long` cambian de tamaño
  entre arquitecturas de 32 y 64 bits.
- **Solución**: Usar tipos fijos (`uint8_t`, `int16_t`, etc.) definidos
  en `<cstdint>` y flags de preprocesador `-DARCH_32BIT` / `-DARCH_64BIT`.
- **Lección**: Nunca asumir el tamaño de los tipos primitivos en C/C++.

### 3. bcm2835 y Concurrencia SPI/I2C

- **Problema**: bcm2835 no es thread-safe. Compartir el bus SPI e I2C
  entre componentes requiere sincronización.
- **Solución**: En este proyecto, el PN532 (SPI) y OLED (I2C) usan buses
  diferentes, evitando conflictos. Para proyectos futuros, usar mutexes
  o secuencias de inicialización cuidadosas.
- **Lección**: Planificar el uso de buses hardware al inicio del diseño.

### 4. Comunicación con PN532

- **Problema**: El PN532 tiene un protocolo de paquetes complejo con
  encabezado, payload, checksum y acknowledgments.
- **Solución**: La implementación actual es simplificada para demostración.
  En producción, se recomienda usar la librería `Adafruit_PN532` o
  implementar el parseo completo de paquetes TLV.
- **Lección**: Leer siempre el datasheet del dispositivo antes de
  implementar el protocolo de comunicación.

### 5. OLED SSD1306 Buffer Management

- **Problema**: El buffer de 1024 bytes debe ser gestionado cuidadosamente
  para evitar escrituras fuera de rango.
- **Solucción**: Validar siempre coordenadas antes de acceder al buffer.
- **Lección**: Usar constantes nombradas (`OLED_WIDTH`, `OLED_HEIGHT`)
  en lugar de valores mágicos.

### 6. Makefile con Detección Automática

- **Problema**: El Makefile debe funcionar tanto en desarrollo (x86)
  como en producción (Raspberry Pi ARM).
- **Solución**: Usar `$(shell find ...)` para descubrir fuentes
  automáticamente y `uname -m` para detección de arquitectura.
- **Lección**: Automatizar tanto como posible para reducir errores
  de configuración manual.

## Buenas Prácticas Aplicadas

1. **Const-correctness**: Todos los métodos de solo lectura son `const`.
2. **RAII**: Recursos se adquieren en `begin()` y liberan en destructores.
3. **Smart pointers**: `std::unique_ptr` elimina la necesidad de `delete`.
4. **Namespaces**: Separan claramente el núcleo (`Device`) de los drivers (`Display`).
5. **Documentación Doxygen**: Comentarios en cada función, clase y archivo.
6. **Compilación limpia**: `-Wall -Wextra` sin warnings.

## Recomendaciones para el Futuro

- Considerar usar CMake para proyectos más grandes.
- Añadir tests unitarios con Google Test o Catch2.
- Implementar un sistema de logging configurable.
- Añadir manejo de interrupciones para eventos NFC en tiempo real.
