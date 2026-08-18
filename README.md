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
├── include/          # (Crealo) contendra todos los archivos .h
├── src/              # (YA EXISTE) Contiene todos los archivos .cpp
├── assets/           # (YA EXISTE) Para recursos como la base de datos
├── CMakeLists.txt    # (YA EXISTE) Archivo principal de configuración
├── README.md
└── .gitignore
```

- **Carpeta `build/`**: Esta carpeta **no está en el repositorio**. Se crea durante el proceso de compilación y contendrá todos los archivos generados (objetos, ejecutable, etc.). **Tú la crearás en el siguiente paso.**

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
./ProyectoSRM

# En Windows (el ejecutable podría llamarse 'reproductor.exe')
./ProyectoSRM.exe
```


---

# 🚀 Flujo de Trabajo Estándar
# Paso 1: Verificar el estado actual
```
# Ver qué archivos han cambiado
git status

# Ver los cambios en detalle (opcional)
git diff
```
# Paso 2: Bajar los cambios del repositorio remoto
```
# Descargar y fusionar los cambios de otros
git pull origin main
# O si trabajas en otra rama
git pull origin develop
```
¿Qué pasa si hay conflictos?

Git te avisará. Debes resolverlos manualmente editando los archivos.

Luego, haz git add y git commit para finalizar la fusión.

# Paso 3: Preparar tus cambios para subir
```
# Agregar archivos específicos
git add src/main.cpp
git add include/DatabaseManager.h

# O agregar todos los archivos modificados
git add

# Verificar qué se agregó
git status
```
# Paso 4: Guardar los cambios localmente (commit)
```
# Hacer commit con un mensaje descriptivo
git commit -m "feat: agregar función de búsqueda de canciones"

# O hacer commit de todos los archivos trackeados
git commit -am "fix: corregir error al eliminar canciones"
```
Reglas para mensajes de commit:

+ 📝 feat: Nueva funcionalidad

+ 🐛 fix: Corrección de errores

+ 📚 docs: Cambios en documentación

+ 🎨 style: Formato, espacios, etc.

+ ♻️ refactor: Refactorización de código

+ ✅ test: Añadir o modificar pruebas

# Paso 5: Subir cambios al repositorio remoto
```
# Subir los commits a la rama actual
git push origin main

# O si trabajas en otra rama
git push origin develop
```

# Ejemplo Completo: Comienzo
```
#Comienzo del día: Bajar cambios
cd /ruta/a/tu/proyecto/ProyectoSRM

# 1. Ver estado actual
git status

# 2. Bajar cambios de otros
git pull origin main
```
# Durante el día: Trabajar en el código
```
# 3. Modificar archivos (ej. src/main.cpp)
# ... editas el código ...

# 4. Ver cambios
git status

# 5. Ver cambios en detalle
git diff src/main.cpp

# 6. Agregar archivos modificados
git add src/main.cpp       #o git add . para todos los cambios hechos

# 7. Hacer commit
git commit -m "feat: agregar menú de opciones en terminal"
```
