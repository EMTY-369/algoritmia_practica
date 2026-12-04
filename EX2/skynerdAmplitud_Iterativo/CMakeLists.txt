cmake_minimum_required(VERSION 4.3)
project(skynerdAmplitud_Iterativo)

set(CMAKE_CXX_STANDARD 20)

add_executable(skynerdAmplitud_Iterativo main.cpp
        BibliotecaCola/funcionesCola.cpp
        BibliotecaArbolBinarioBusqueda/funcionesArbolBinarioBusqueda.cpp)
