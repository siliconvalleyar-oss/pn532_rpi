# TODO.md - Tareas Pendientes

## Estado Actual

**Versión**: 0.1.0  
**Estado**: Funcional pero pendiente de validación en hardware real.

## Tareas Urgentes (Prioridad Alta)

- [ ] Validar compilación en Raspberry Pi hardware real (32 y 64 bits).
- [ ] Verificar comunicación SPI con PN532 (test de loopback).
- [ ] Verificar comunicación I2C con OLED SSD1306.
- [ ] Probar `--version` en hardware real.
- [ ] Validar secuencia de inicialización del SSD1306.

## Tareas de Código (Prioridad Alta)

- [ ] Implementar parseo completo del protocolo PN532 (TLV).
- [ ] Añadir validación de checksum en respuestas del PN532.
- [ ] Implementar SAMConfiguration correctamente (no simplificado).
- [ ] Añadir timeout en operaciones de lectura NFC.
- [ ] Manejar errores de comunicación SPI.
- [ ] Añadir `#include <cstdlib>` para `abs()` en drawLine().

## Tareas de Testing (Prioridad Media)

- [ ] Crear tests unitarios con Google Test.
- [ ] Configurar GitHub Actions para CI.
- [ ] Añadir tests de mock para bcm2835.
- [ ] Ejecutar valgrind para detección de fugas de memoria.
- [ ] Test de rendimiento de lectura NFC (latencia).

## Tareas de Documentación (Prioridad Media)

- [ ] Añadir ejemplos en `examples/` directory.
- [ ] Generar documentación Doxygen automática (docs/doxygen/).
- [ ] Añadir diagramas UML visuales (no solo ASCII).
- [ ] Traducir documentación al inglés (versiones bilingües).

## Tareas de Características (Prioridad Media)

- [ ] Soporte de comunicación UART para PN532.
- [ ] Soporte de comunicación I2C para PN532.
- [ ] Implementar funciones gráficas completas (círculos, relleno).
- [ ] Añadir animaciones en pantalla OLED.
- [ ] Almacenamiento local de UIDs (histórico).
- [ ] Daemon systemd para auto-inicio.

## Tareas de Futuro (Prioridad Baja)

- [ ] Integración Bluetooth (RFCOMM).
- [ ] API REST (HTTP server integrado).
- [ ] Base de datos SQLite para UIDs.
- [ ] Soporte para múltiples lectores PN532.
- [ ] Dockerización para test.
- [ ] OTA updates.
- [ ] Web dashboard de administración.

## Notas de Implementación

```
NOTA: El archivo src/oled/SSD1306_OLED_graphics.cpp tiene 
drawCircle() y drawTriangle() con implementaciones parciales.
Necesitan revisión y corrección para producción.
```
