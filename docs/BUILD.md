# BUILD.md - Instrucciones de Compilación

## Requisitos Previos

- Raspberry Pi (modelo 3B, 3B+, 4, Zero W o superior recomendado)
- Raspberry Pi OS (32 bits o 64 bits)
- g++ con soporte C++14 o superior
- make
- Librería bcm2835 instalada

## Instalación de Dependencias

Antes de compilar, instale las dependencias:

```bash
sudo ./scripts/install_deps.sh
```

Este script instalará:
- build-essential, g++, gcc, make
- git
- bcm2835 (compilado e instalado desde el repositorio oficial)
- i2c-tools
- GitHub CLI (gh) - opcional

## Compilación

### Método 1: Usando Make (recomendado)

```bash
cd /path/al/proyecto/pn532_rpi
make
```

El archivo `Makefile` detecta automáticamente la arquitectura (32 o 64 bits)
y ajusta las banderas de compilación en consecuencia.

### Método 2: Compilación Manual

```bash
g++ -std=c++11 -O2 -Wall -Wextra -DVERSION=\"$(cat VERSION)\" \
    -Iinclude \
    src/*.cpp src/oled/*.cpp -o bin/App -lbcm2835
```

## Opciones de Make

| Comando | Descripción |
|--------|-------------|
| `make` o `make all` | Compila el proyecto completo. |
| `make clean` | Elimina los archivos objeto. |
| `make distclean` | Elimina objetos y el binario final. |
| `make install` | Instala el binario en `/usr/local/bin/pn532`. |
| `make run` | Compila y ejecuta el binario. |
| `make deps` | Muestra los archivos detectados y configuración. |

## Archivos Generados

```
bin/
└── App                  # Binario ejecutable final
obj/
└── src/
    ├── main.o
    ├── Device_t.o
    └── oled/
        ├── SSD1306_OLED.o
        ├── SSD1306_OLED_font.o
        ├── SSD1306_OLED_graphics.o
        └── SSD1306_OLED_Print.o
```

## Definición de Versión en Tiempo de Compilación

La versión del software se lee del archivo `VERSION` y se inyecta en el código
mediante la macro `-DVERSION=\"X.Y.Z\"`. Para cambiar la versión:

```bash
echo "1.0.0" > VERSION
make clean && make
```

## Compatibilidad de Arquitectura

El Makefile detecta la arquitectura automáticamente:

- **32 bits (armv6l, armv7l)**: Añade flag `-DARCH_32BIT`
- **64 bits (aarch64)**: Añade flag `-DARCH_64BIT`
- **Otros (x86, etc.)**: Compilación de test sin flags específicas

## Verificación de la Compilación

Verifique que el binario se generó correctamente:

```bash
./bin/App --version
```

Salida esperada:
```
App v0.1.0
```
