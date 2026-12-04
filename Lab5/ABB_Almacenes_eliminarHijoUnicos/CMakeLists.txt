cmake_minimum_required(VERSION 4.3)
project(ABB_Almacenes_eliminarHijoUnicos)

set(CMAKE_CXX_STANDARD 20)

add_executable(ABB_Almacenes_eliminarHijoUnicos main.cpp
        BibliotecaArbolBinarioBusqueda/funcionesArbolBinarioBusqueda.cpp
        BibliotecaPila/funcionesPila.cpp)
