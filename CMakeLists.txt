cmake_minimum_required(VERSION 3.20)
project(ELECTRICAL_CALC2 C)

set(CMAKE_C_STANDARD 99)

# Opcion para compilar pruebas
option(BUILD_TESTS "Build tests" ON)

# Incluir directorios de cabeceras
include_directories(src)

# Archivos fuente comunes
set(SOURCES
        src/ac_power.c
        src/output.c
        src/main.c
)

# Ejecutable principal
add_executable(${PROJECT_NAME} ${SOURCES})

if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()