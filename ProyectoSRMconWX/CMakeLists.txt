cmake_minimum_required(VERSION 3.10)
project(ProyectoSRMconWX CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_library(SQLITE3_LIBRARY NAMES sqlite3 REQUIRED)
message(STATUS "SQLite3 encontrado: ${SQLITE3_LIBRARY}")

find_package(wxWidgets 3.2 REQUIRED COMPONENTS core base media)
include(${wxWidgets_USE_FILE})
message(STATUS "wxWidgets encontrado: ${wxWidgets_LIBRARIES}")

include_directories(include GUI)

file(GLOB SOURCES "src/*.cpp" "GUI/*.cpp" "include/*.h")
# Copia la carpeta assets al directorio de compilación automáticamente
file(COPY "${CMAKE_CURRENT_SOURCE_DIR}/assets" DESTINATION "${CMAKE_CURRENT_BINARY_DIR}")


add_executable(${PROJECT_NAME} ${SOURCES})

target_link_libraries(${PROJECT_NAME} PRIVATE 
    ${SQLITE3_LIBRARY}
    ${wxWidgets_LIBRARIES}
)

if(UNIX AND NOT APPLE)
    target_link_libraries(${PROJECT_NAME} PRIVATE pthread dl)
endif()