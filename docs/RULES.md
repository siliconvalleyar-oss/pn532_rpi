# RULES.md - Reglas del Proyecto

## Reglas de Codificación

### 1. Estilo de Código

- **Lenguaje**: C++14 estándar.
- **Indentación**: 4 espacios (no usar tabs).
- **Longitud máxima de línea**: 100 caracteres.
- **Nombres de archivos**: minúsculas con `_` (snake_case).
- **Nombres de clases**: PascalCase con `_t` sufijo (ej. `Device_t`).
- **Nombres de métodos**: camelCase (ej. `readUID`, `sendCommand`).
- **Nombres de atributos privados**: `m_` prefijo + snake_case (ej. `m_display`).
- **Constantes**: UPPER_SNAKE_CASE (ej. `OLED_WIDTH`).

### 2. Gestión de Memoria

- Usar siempre `std::unique_ptr` para objetos dinámicos.
- Nunca usar `new` o `delete` directamente.
- Evitar memoria dinámica (`malloc`) en preferencia a memoria estática.
- Los buffers deben ser estáticos o de pila (stack).

### 3. Namespaces

- `Device`: Núcleo del lector NFC.
- `Display`: Drivers de pantalla OLED.
- `Display::Font`: Fuentes de caracteres.
- `Display::Graphics`: Funciones gráficas auxiliares.

### 4. Incluye Directivas

- Siempre incluir `#include <memory>` para gestión de memoria.
- Orden de includes:
  1. Headers propios del proyecto
  2. Headers de la librería bcm2835
  3. Headers de la STL

### 5. Documentación

- Comentarios Doxygen (`/** ... */`) en cada archivo, clase y método.
- Explicar: propósito, parámetros, retornos, lógica, decisiones.
- Comentarios en inglés (consistente en todo el proyecto).
- Actualizar `CHANGELOG.md` con cada cambio significativo.

### 6. Versionado

- Leer versión de `VERSION` en tiempo de compilación.
- No leer el archivo VERSION en tiempo de ejecución.
- Mostrar versión al iniciar con `--version`.

### 7. Hardware

- Usar siempre bcm2835 para acceso hardware.
- Velocidad SPI máxima: 1 MHz (recomendado, límite del PN532).
- Velocidad I2C: 400 kHz para OLED.
- Validar siempre coordenadas de píxeles.

## Reglas de Compilación

### Makefile

- Definir siempre `VERSION` leyendo del archivo `VERSION`.
- Compilar todos los `.cpp` en `src/` y subdirectorios.
- Generar objetos en `obj/src/` manteniendo jerarquía.
- Binario final en `bin/App`.
- Enlazar con `-lbcm2835`.
- Soporte 32 y 64 bits con flags condicionales.
- Objetivos: `all`, `clean`, `distclean`, `install`, `run`, `deps`.

## Reglas de Git

- Usar `setup_git.sh` para inicializar el repositorio.
- Rama principal: `main`.
- Usar `git add .` y commit descriptivo.
- No commitear archivos binarios compilados (`bin/`, `obj/`).
- Añadir `.gitignore` para excluir build artifacts.

## Reglas de Documentación

- Completar todos los archivos `.md` de `docs/`.
- No dejar ningún archivo vacío.
- `README.md` debe incluir: descripción, requisitos, compilación,
  compatibilidad 32/64 bits, ejemplos de uso, `--version`, Git setup.

## Reglas de Testing

- Compilar limpio con `-Wall -Wextra` (sin warnings).
- Probar en hardware real (Raspberry Pi + PN532 + OLED).
- Verificar `--version` funciona correctamente.
