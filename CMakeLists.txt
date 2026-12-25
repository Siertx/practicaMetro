cmake_minimum_required(VERSION 3.20)
project(practicaMetro C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(practicaMetro
        main.c
        tElemento.c
        tElemento.h
        tLista.c
        tLista.h
        tCola.c
        tCola.h
        tConjunto.c
        tConjunto.h
        tGrafo.c
        tGrafo.h
)

if (CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(practicaMetro PRIVATE -Wall -Wextra -Wpedantic)
endif ()

# Copiar los ficheros de estaciones al directorio de compilación para ejecutar desde CLion
file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/datos DESTINATION ${CMAKE_CURRENT_BINARY_DIR})
