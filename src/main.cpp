/**
 * @file main.cpp
 * @brief Punto de entrada principal de la aplicación PN532 NFC Reader.
 *
 * Este archivo contiene la función main() que crea una instancia del
 * dispositivo Device_t y ejecuta el bucle principal de lectura NFC.
 */

#include <memory>
#include <cstring>
#include <cstdio>

#include "core/Device_t.hpp"

/**
 * @brief Procesa los argumentos de línea de comandos.
 *
 * @param argc Número de argumentos.
 * @param argv Array de argumentos.
 * @return true si la aplicación debe continuar ejecutándose.
 *         false si se solicitó una salida anticipada (ej. --version).
 */
static bool parseArguments(int argc, char* argv[]) {
    // Verificar si se pasó --version
    if (argc > 1) {
        for (int i = 1; i < argc; i++) {
            if (strcmp(argv[i], "--version") == 0 || strcmp(argv[i], "-v") == 0) {
                // La versión se define en tiempo de compilación via -DVERSION="..."
#ifdef VERSION
                printf("App v%s\n", VERSION);
#else
                printf("App v0.0.0\n");
#endif
                return false;
            }
        }
    }
    return true;
}

/**
 * @brief Función principal del programa.
 *
 * Crea una instancia de Device::Device_t utilizando std::unique_ptr para
 * la gestión automática de memoria, e inicia el bucle principal de lectura
 * de tarjetas NFC.
 *
 * @param argc Número de argumentos de la línea de comandos.
 * @param argv Array de argumentos.
 * @return 0 si la ejecución fue exitosa, 1 en caso de error.
 */
int main(int argc, char* argv[]) {
    // Procesar argumentos de línea de comandos
    if (!parseArguments(argc, argv)) {
        return 0;
    }

    // Crear el dispositivo usando memoria inteligente
    auto device = std::make_unique<Device::Device_t>();

    // Iniciar el bucle principal
    device->run();

    // La memoria se libera automáticamente al salir del ámbito
    return 0;
}
