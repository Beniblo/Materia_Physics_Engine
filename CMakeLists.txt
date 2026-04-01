cmake_minimum_required(VERSION 3.15)
project(MateriaPhysicsEngine VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# --- CONFIGURACIÓN MANUAL DE RAYLIB ---
# Cambia esta ruta si el nombre de la carpeta que descomprimiste es distinto
set(RAYLIB_DIR "${CMAKE_CURRENT_SOURCE_DIR}/lib/raylib-5.0_win64_msvc16")

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)
include_directories("${RAYLIB_DIR}/include")

# Buscamos la librería física (.lib)
link_directories("${RAYLIB_DIR}/lib")

set(SOURCES src/main.cpp)
add_executable(${PROJECT_NAME} ${SOURCES})

# Vinculamos la librería de raylib y las de Windows que necesita
target_link_libraries(${PROJECT_NAME} PRIVATE 
    raylib 
    winmm 
    gdi32 
    user32 
    shell32
)

if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /W4)
endif()