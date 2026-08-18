cmake_minimum_required(VERSION 3.10)
project(ProyectoSRM CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 1. Buscar la librería sqlite3 en los directorios del sistema (/usr/lib, etc.)
find_library(SQLITE3_LIBRARY NAMES sqlite3 REQUIRED)

# 2. Incluir la carpeta "include" de tu proyecto
include_directories(include)

# 3. Obtener todos los archivos .cpp de la carpeta src
file(GLOB SOURCES "src/*.cpp")

# 4. Crear el ejecutable
add_executable(${PROJECT_NAME} ${SOURCES})

# 5. Enlazar directamente la librería sqlite3 encontrada
target_link_libraries(${PROJECT_NAME} PRIVATE ${SQLITE3_LIBRARY})