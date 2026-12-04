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
option(ENABLE_COVERAGE "Habilita cobertura de codigo" OFF)

if(ENABLE_COVERAGE)
    target_compile_options(op-vetores PRIVATE --coverage)
    target_link_options(op-vetores PRIVATE --coverage)
endif()

enable_testing()

add_test(
    NAME teste_1
    COMMAND bash
        ${CMAKE_SOURCE_DIR}/tests/executa_testes.sh
        $<TARGET_FILE:op-vetores>
        ${CMAKE_SOURCE_DIR}/tests/inputs/test1_in.txt
        ${CMAKE_SOURCE_DIR}/tests/outputs/test1_out.txt
        0
)
add_test(
    NAME teste_2
    COMMAND bash
        ${CMAKE_SOURCE_DIR}/tests/executa_testes.sh
        $<TARGET_FILE:op-vetores>
        ${CMAKE_SOURCE_DIR}/tests/inputs/test2_in.txt
        ${CMAKE_SOURCE_DIR}/tests/outputs/test2_out.txt
        1
)

add_test(
    NAME teste_3
    COMMAND bash
        ${CMAKE_SOURCE_DIR}/tests/executa_testes.sh
        $<TARGET_FILE:op-vetores>
        ${CMAKE_SOURCE_DIR}/tests/inputs/test3_in.txt
        ${CMAKE_SOURCE_DIR}/tests/outputs/test3_out.txt
        0
)

add_test(
    NAME teste_4
    COMMAND bash
        ${CMAKE_SOURCE_DIR}/tests/executa_testes.sh
        $<TARGET_FILE:op-vetores>
        ${CMAKE_SOURCE_DIR}/tests/inputs/test4_in.txt
        ${CMAKE_SOURCE_DIR}/tests/outputs/test4_out.txt
        0
)