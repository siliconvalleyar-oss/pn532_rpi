# WORKFLOW.md - Flujo de Trabajo del Proyecto

## Introducción

Este documento describe el flujo de trabajo recomendado para desarrollar,
compilar, probar y desplegar el proyecto PN532 NFC Reader.

## Flujo de Desarrollo

```
┌─────────────────┐
│  1. Planificación  │
│  (issues, TODO)   │
└────────┬─────────┘
         │
         ▼
┌─────────────────┐
│  2. Desarrollo    │
│  - Crear branch   │
│  - Escribir código│
│  - Comentarios    │
└────────┬─────────┘
         │
         ▼
┌─────────────────┐
│  3. Testing       │
│  - make clean    │
│  - make          │
│  - Test hardware │
└────────┬─────────┘
         │
         ▼
┌─────────────────┐
│  4. Documentación  │
│  - Actualizar .md │
│  - CHANGELOG      │
└────────┬─────────┘
         │
         ▼
┌─────────────────┐
│  5. Commit & Push │
│  - git commit     │
│  - git push      │
└────────┬─────────┘
         │
         ▼
┌─────────────────┐
│  6. Pull Request  │
│  - Revisión de    │
│    código         │
│  - Merge          │
└─────────────────┘
```

## Branching Strategy

```
main (estable)  ←── develop (desarrollo)
                    │
                    ├── feature/oled-driver
                    ├── feature/pn532-spi
                    ├── bugfix/spi-clock
                    └── hotfix/critical-bug
```

### Tipos de Branches

| Branch | Propósito | Convención |
|--------|-----------|------------|
| `main` | Código estable en producción | Protegido, PRs obligatorias |
| `develop` | Desarrollo activo | Base para features |
| `feature/*` | Nuevas funcionalidades | Desde develop, hacia develop |
| `bugfix/*` | Correcciones de bugs | Desde develop, hacia develop |
| `hotfix/*` | Urgencias de producción | Desde main, hacia main + develop |

## Flujo de Trabajo Diario

### Mañana

1. `git pull origin develop`
2. Revisar issues asignados en GitHub.
3. Crear/activar un branch de trabajo:

    ```bash
    git checkout -b feature/nueva-funcionalidad develop
    ```

### Desarrollo

1. Escribir código con comentarios Doxygen.
2. Compilar y testear:

    ```bash
    make clean && make
    ./bin/App --version
    ```

3. Testear en hardware (Raspberry Pi + PN532 + OLED).

### Finalizar

1. Actualizar documentación (`docs/*.md`, `CHANGELOG.md`).
2. Commitear:

    ```bash
    git add .
    git commit -m "feat: descripción concisa"
    ```

3. Push y crear Pull Request:

    ```bash
    git push origin feature/nueva-funcionalidad
    gh pr create --reviewer "@team" --fill
    ```

## Mensajes de Commit

Formato: `<tipo>: <descripción>`

| Tipo | Uso |
|------|-----|
| `feat` | Nueva funcionalidad |
| `fix` | Corrección de bug |
| `docs` | Cambios en documentación |
| `style` | Formato, espacios, etc. |
| `refactor` | Refactorización |
| `test` | Añadir o modificar tests |
| `chore` | Tareas de mantenimiento |

Ejemplos:

```bash
git commit -m "feat: add SPI communication for PN532"
git commit -m "fix: resolve OLED buffer overflow in write()"
git commit -m "docs: update BUILD.md with cross-compilation"
```

## CI/CD (Futuro)

- Build en Raspberry Pi (emulador QEMU o hardware real).
- Ejecución de tests estáticos (cppcheck, clang-tidy).
- Escaneo de seguridad.
- Deploy automático a repositorio de paquetes.

## Versionamiento

- Formato: `MAJOR.MINOR.PATCH` (Semantic Versioning)
- Version se almacena en `VERSION`.
- Se inyecta al compilar con `-DVERSION`.
- `main` siempre contiene la última versión estable con tag.
