# CONTRIBUTING.md - Guía de Contribución

¡Gracias por tu interés en contribuir al proyecto PN532 NFC Reader!

## Código de Conducta

- Sé respetuoso y constructivo en tus interacciones.
- Respeta las normas de estilo del código establecidas.
- Proporciona explicaciones claras en tus pull requests.

## Cómo Contribuir

1. **Fork** el repositorio en GitHub.
2. **Crea un branch** para tu característica o corrección:

   ```bash
   git checkout -b feature/nueva-funcionalidad
   ```

3. **Desarrolla** tu cambio siguiendo las normas de estilo.
4. **Prueba** que el código compila correctamente:

   ```bash
   make clean && make
   ```

5. **Commitea** con un mensaje descriptivo:

   ```bash
   git commit -m "feat: agregar soporte para UART"
   ```

6. **Push** a tu fork y crea un **Pull Request**.

## Normas de Estilo de Código

- **Lenguaje**: C++14
- **Indentación**: 4 espacios (no tabs)
- **Nombres de variables**: `m_member` para atributos privados (snake_case)
- **Nombres de funciones**: camelCase (ej. `readUID`, `sendCommand`)
- **Nombres de clases**: PascalCase (ej. `Device_t`)
- **Namespaces**: `Device`, `Display`
- **Const-correctness**: Usar `const` siempre que sea posible
- **Smart pointers**: Usar `std::unique_ptr` en lugar de `new`/`delete`
- **Comentarios**: Documentar cada clase, método y función con Doxygen

## Estructura de Archivos

```
include/
├── core/        # Cabeceras del núcleo
├── drivers/     # Cabeceras de drivers
├── engine/      # Cabeceras del motor
├── oled/        # Cabeceras de OLED
├── security/    # Cabeceras de seguridad
└── nlohmann/    # Librería JSON
src/
├── engine/      # Fuentes del motor
├── oled/        # Fuentes de OLED
├── Device_t.cpp # Implementación del núcleo
└── main.cpp     # Archivo principal
```

## Pull Requests

- Mantén los PRs enfocados en un solo tema.
- Incluye pruebas si aplica.
- Documenta tu cambio en `docs/CHANGELOG.md`.
- Asegúrate de que compila con `make`.

## Testing

- Verifica la compilación con `make`.
- Prueba en hardware real (Raspberry Pi + PN532 + OLED).
- Reporta bugs en la sección de *Issues* de GitHub.

## Reportar Bugs

1. Usa la plantilla de issue proporcionada.
2. Incluye: versión del software, modelo de Raspberry Pi, salida de `make`,
   y descripción detallada del problema.
