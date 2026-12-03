cmake_minimum_required(VERSION 3.16)

project(jenkins-vetores-c C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(op-vetores
    src/vetor.c
    src/operacoes_vet.c
    src/main.c
)

target_include_directories(op-vetores PRIVATE include)