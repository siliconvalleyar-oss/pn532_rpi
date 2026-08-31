# ROADMAP.md - Hoja de Ruta del Proyecto

## Versión 0.1.0 (Entregada - 2026-08-31)

Estado: ✅ **COMPLETA**

- [x] Estructura de directorios del proyecto
- [x] Clase `Device_t` con inicialización bcm2835
- [x] Comunicación SPI con PN532
- [x] Driver pantalla OLED SSD1306 (I2C)
- [x] Lectura de UID de tarjetas NFC
- [x] Visualización en pantalla OLED
- [x] Makefile con soporte 32/64 bits
- [x] Gestión de versión en tiempo de compilación
- [x] Argumento `--version`
- [x] Scripts de instalación (`install_deps.sh`, `setup_git.sh`)
- [x] Documentación completa (28 archivos `.md`)
- [x] Licencia MIT

---

## Versión 0.2.0 (Próxima)

Estado: 🔄 **En planificación**

Prioridad Alta:
- [ ] Implementación completa del protocolo PN532 (TLV parsing)
- [ ] Verificación de firmware del PN532
- [ ] Soporte para múltiples tecnologías (NFC-A, NFC-B, Smart Card)
- [ ] Tests unitarios con framework C++
- [ ] Sistema de logging configurable
- [ ] Manejo de errores robusto con códigos de retorno

Prioridad Media:
- [ ] Soporte de comunicación UART para PN532
- [ ] Soporte de comunicación I2C para PN532 (además de SPI)
- [ ] Funciones gráficas completas (círculos, triángulos, relleno)
- [ ] Animaciones en pantalla OLED
- [ ] Almacenamiento local de UIDs registrados

Prioridad Baja:
- [ ] Integración Bluetooth (ver `BLUETOOTH.md`)
- [ ] Web API REST para consultar UIDs
- [ ] Soporte para RFID de 125 kHz
- [ ] Integración con Home Assistant

---

## Versión 0.3.0 (Futura)

Estado: 🟡 **Por definir**

- [ ] Daemon de sistema con autostart (systemd)
- [ ] Base de datos local (SQLite) para histórico de UIDs
- [ ] Soporte de múltiples lectores PN532 simultáneos
- [ ] Pantalla táctil y UI interactiva
- [ ] OTA (Over-The-Air) updates
- [ ] Dockerización para entornos de test

---

## Cronología Aproximada

| Versión | Fecha Estimada | Hito Principal |
|---------|----------------|----------------|
| 0.1.0 | 2026-08-31 | ✅ Versión inicial funcional |
| 0.2.0 | 2026-10-15 | Protocolo PN532 completo + tests |
| 0.2.5 | 2026-11-01 | Soporte UART/I2C |
| 0.3.0 | 2027-01-15 | Daemon + base de datos |
| 1.0.0 | 2027-03-01 | Versión estable con CI/CD |

## Prioridades Actuales

1. Verificar compilación en hardware real (Raspberry Pi 4).
2. Implementar protocolo TLV completo para PN532.
3. Añadir tests unitarios.
4. Mejorar la documentación de la API.
