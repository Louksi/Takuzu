cmake_minimum_required(VERSION 2.6)

project(game_text C)

include(CTest)
enable_testing()

set(CMAKE_C_FLAGS "-std=c99 -g -Wall")

add_executable(game_text game_text.c)
add_executable(game_test_pgodbert game_test_pgodbert.c)

target_link_libraries(game_text game -L.)

add_test(test_pgodbert_dummy ./game_test_pgodbert dummy)