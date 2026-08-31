#!/bin/bash
# ============================================================
# setup_git.sh - Script interactivo de configuración Git
# Proyecto: PN532 NFC Reader para Raspberry Pi
# ============================================================
# Este script configura un repositorio Git local y remoto para
# el proyecto. Pregunta interactivamente los datos del usuario.
# ============================================================

set -e

echo "========================================"
echo "Configuración de repositorio Git"
echo "========================================"

# Valores por defecto (del archivo prompt.md)
DEFAULT_PROJECT_NAME="pn532_rpi"
DEFAULT_GIT_USER="siliconvalleyar-oss"

# Preguntar nombre del proyecto
read -p "Nombre del repositorio (project) [$DEFAULT_PROJECT_NAME]: " PROJECT_NAME
PROJECT_NAME=${PROJECT_NAME:-$DEFAULT_PROJECT_NAME}
echo "  Nombre del proyecto: $PROJECT_NAME"

# Preguntar usuario de Git/GitHub
read -p "Usuario de GitHub [$DEFAULT_GIT_USER]: " GIT_USER
GIT_USER=${GIT_USER:-$DEFAULT_GIT_USER}
echo "  Usuario de GitHub: $GIT_USER"

# Preguntar visibilidad
echo ""
echo "Visibilidad del repositorio:"
echo "  1) Público (public)"
echo "  2) Privado (private)"
read -p "Selecciona visibilidad [1]: " VIS_CHOICE
case "$VIS_CHOICE" in
    2)
        VISIBILITY="--private"
        VIS_LABEL="privado"
        ;;
    *)
        VISIBILITY="--public"
        VIS_LABEL="público"
        ;;
esac
echo "  Visibilidad: $VIS_LABEL"

echo ""
echo "========================================"
echo "Resumen de configuración:"
echo "  Repositorio: $GIT_USER/$PROJECT_NAME"
echo "  Visibilidad: $VIS_LABEL"
echo "========================================"
echo ""

# Verificar si Git está instalado
if ! command -v git &> /dev/null; then
    echo "ERROR: Git no está instalado."
    echo "Instálalo con: sudo apt-get install git"
    exit 1
fi

# Verificar si Git está configurado
if ! git config --global user.name &> /dev/null; then
    echo "Configurando usuario de Git..."
    git config --global user.name "$GIT_USER"
fi
if ! git config --global user.email &> /dev/null; then
    echo "Configurando email de Git..."
    read -p "Correo electrónico para Git: " GIT_EMAIL
    git config --global user.email "$GIT_EMAIL"
fi

# Inicializar repositorio si no existe
if [ ! -d ".git" ]; then
    echo "Inicializando repositorio Git..."
    git init
    git branch -M main
else
    echo "El repositorio Git ya está inicializado."
fi

# Añadir todos los archivos
echo "Añadiendo archivos al repositorio..."
git add .

# Crear commit inicial
echo "Creando commit inicial..."
git commit -m "Initial commit: PN532 NFC Reader for Raspberry Pi"

# Verificar si GitHub CLI está instalado
if command -v gh &> /dev/null; then
    echo ""
    echo "GitHub CLI detectado. Creando repositorio remoto..."

    # Verificar autenticación
    if ! gh auth status &> /dev/null 2>&1; then
        echo "No estás autenticado en GitHub."
        echo "Ejecuta: gh auth login"
        echo "Selecciona: GitHub.com, HTTPS, Sí (SSH), Sí (git)"
        echo "Y sigue las instrucciones de autenticación."
        exit 1
    fi

    # Crear repositorio en GitHub
    gh repo create "$GIT_USER/$PROJECT_NAME" $VISIBILITY --source=. --remote=origin --push

    echo ""
    echo "========================================"
    echo "Repositorio creado y subido exitosamente!"
    echo "URL: https://github.com/$GIT_USER/$PROJECT_NAME"
    echo "========================================"
else
    echo ""
    echo "GitHub CLI (gh) no está instalado."
    echo ""
    echo "Para crear el repositorio manualmente:"
    echo "1. Ve a https://github.com/new"
    echo "2. Nombre del repositorio: $PROJECT_NAME"
    echo "3. Visibilidad: $([ "$VIS_LABEL" = "público" ] && echo "Public" || echo "Private")"
    echo "4. NO inicialices con README, .gitignore ni licencia"
    echo "5. Haz clic en 'Create repository'"
    echo ""
    echo "Luego ejecuta estos comandos:"
    echo ""
    echo "  git remote add origin https://github.com/$GIT_USER/$PROJECT_NAME.git"
    echo "  git push -u origin main"
    echo ""

    # Guardar URLs para instrucciones manuales
    echo "#!/bin/bash" > setup_git_remote.sh
    echo "git remote add origin https://github.com/$GIT_USER/$PROJECT_NAME.git" >> setup_git_remote.sh
    echo "git push -u origin main" >> setup_git_remote.sh
    chmod +x setup_git_remote.sh
    echo "Se ha creado setup_git_remote.sh con los comandos para configururar el remoto."
fi
