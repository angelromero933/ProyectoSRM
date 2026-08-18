```markdown
## 📝 Guía de Instalación y Compilación para el ProyectoSRM

Esta guía te llevará paso a paso desde la instalación de las herramientas necesarias hasta la ejecución del programa, tanto en Windows como en Linux.

---

### 1. 📋 Instalación de Herramientas Necesarias (Requisitos)

Antes de clonar el repositorio, asegúrate de tener instalado el siguiente software en tu sistema.

#### 🐧 Linux (Ubuntu/Debian/Lubuntu)

Abre una terminal y ejecuta el siguiente comando para instalar todo lo necesario:

```bash
sudo apt update
sudo apt install git build-essential cmake libsqlite3-dev
```

- **`git`**: Para clonar el repositorio.
- **`build-essential`**: Incluye el compilador `g++` y herramientas de compilación.
- **`cmake`**: El sistema de construcción que usamos para generar los archivos de compilación.
- **`libsqlite3-dev`**: La librería de desarrollo de SQLite3.

#### 🪟 Windows

1. **Git**: Descarga e instala Git desde [git-scm.com](https://git-scm.com/download/win). Durante la instalación, asegúrate de seleccionar la opción para usar Git desde la línea de comandos.

2. **Compilador (g++) y CMake**:
   - La forma más sencilla es instalar **MSYS2**.
   - Sigue la guía de instalación en [msys2.org](https://www.msys2.org/).
   - Una vez instalado, abre la terminal de MSYS2 (MSYS2 UCRT64) y ejecuta:
   
   ```bash
   pacman -Syu
   pacman -S --needed base-devel mingw-w64-ucrt-x86_64-toolchain mingw-w64-ucrt-x86_64-cmake git
   ```
   
   Esto instalará `g++`, `cmake` y `git`.

3. **SQLite3**: La librería no suele instalarse por separado. La incluiremos directamente en el proyecto. Puedes descargar los archivos de cabecera (`sqlite3.h`) y la librería (`sqlite3.dll`) desde [sqlite.org/download.html](https://www.sqlite.org/download.html) y colocarlos en una carpeta `external/sqlite/` en el proyecto. **O, más fácil**, usaremos la opción de CMake para descargarla automáticamente (recomendado).

---

### 2. 🔽 Clonar el Repositorio

Abre tu terminal (Linux) o la terminal de MSYS2 (Windows) y navega a la carpeta donde quieras descargar el proyecto.

```bash
# Reemplaza la URL con la correcta cuando la tengas
git clone https://github.com/angelromero933/ProyectoSRM.git
cd ProyectoSRM
```

---

### 3. 📁 Estructura del Proyecto: Carpetas `include` y `build`

Dentro del repositorio, encontrarás la siguiente estructura de carpetas:

```
ProyectoSRM/
├── include/          # (YA EXISTE) Contiene todos los archivos .h
├── src/              # (YA EXISTE) Contiene todos los archivos .cpp
├── assets/           # (YA EXISTE) Para recursos como la base de datos
├── CMakeLists.txt    # (YA EXISTE) Archivo principal de configuración
├── README.md
└── .gitignore
```

- **Carpeta `include/`**: Esta carpeta **ya existe** en el repositorio y contiene los archivos de cabecera (`.h`). **No necesitas crearla tú.** Contiene el código necesario para que el proyecto compile.
- **Carpeta `build/`**: Esta carpeta **no está en el repositorio**. Se crea durante el proceso de compilación y contendrá todos los archivos generados (objetos, ejecutable, etc.). **Tú la crearás en el siguiente paso.**

> **Nota sobre el include**: El repositorio ya incluye `include/` porque es parte del código fuente. No debes crearla, solo asegurarte de que esté presente. La carpeta `build/` sí debes crearla y nunca subirla al repositorio (está en `.gitignore`).

---

### 4. 🛠️ Proceso de Compilación

Este es el proceso para compilar el proyecto por primera vez.

#### 1. Crear la carpeta `build` y entrar a ella

```bash
mkdir build
cd build
```

#### 2. Configurar el proyecto con CMake

Este comando lee el archivo `CMakeLists.txt` y prepara el entorno de compilación.

```bash
cmake ..
```

- **En Linux**: Si todo está instalado correctamente, CMake encontrará SQLite3 automáticamente.
- **En Windows (MSYS2)**: CMake también debería encontrar las librerías si las instalaste con `pacman`. Si tienes problemas, asegúrate de que las rutas de CMake estén bien.

#### 3. Compilar el proyecto

Este comando inicia la compilación propiamente dicha.

```bash
cmake --build .
```

O, alternativamente, si el sistema generó un `Makefile` (lo cual es común en Linux y MSYS2), puedes usar:

```bash
make
```

#### 4. Ejecutar el programa

Una vez compilado, el ejecutable se encontrará dentro de la carpeta `build/`.

```bash
# En Linux (el ejecutable se llama 'reproductor')
./reproductor

# En Windows (el ejecutable podría llamarse 'reproductor.exe')
./reproductor.exe
```

---
