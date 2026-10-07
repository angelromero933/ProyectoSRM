cmake_minimum_required(VERSION 3.15)
project(ProyectoSRM LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()

# SQLite Local (terceros/sqlite)
add_library(sqlite3_local STATIC terceros/sqlite/sqlite3.c)
target_include_directories(sqlite3_local PUBLIC terceros/sqlite)
if(UNIX)
    find_package(Threads REQUIRED)
    target_link_libraries(sqlite3_local PUBLIC Threads::Threads ${CMAKE_DL_LIBS} m)
endif()

include_directories(include)
file(GLOB SOURCES "src/*.cpp")
add_executable(${PROJECT_NAME} ${SOURCES})
target_link_libraries(${PROJECT_NAME} PRIVATE sqlite3_local)

# Runtime estático
if(MSVC)
    set_property(TARGET ${PROJECT_NAME} sqlite3_local PROPERTY
        MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    target_compile_options(${PROJECT_NAME} PRIVATE /utf-8)
else()
    target_link_options(${PROJECT_NAME} PRIVATE -static-libgcc -static-libstdc++)
    if(WIN32)
        target_link_options(${PROJECT_NAME} PRIVATE -static)
    endif()
endif()