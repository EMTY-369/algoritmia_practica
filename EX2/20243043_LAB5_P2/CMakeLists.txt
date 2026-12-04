cmake_minimum_required(VERSION 4.3)
project(20243043_LAB5_P2)

set(CMAKE_CXX_STANDARD 20)

add_executable(20243043_LAB5_P2 main.cpp
        BibliotecaArbolBinarioBusqueda/funcionesArbolBinarioBusqueda.cpp
        BibliotecaArbolBinarioBusqueda/NodoArbolBinarioBusqueda.h
        BibliotecaArbolBinarioBusqueda/ArbolBinarioBusqueda.h
        BibliotecaPila/funcionesPila.cpp)
