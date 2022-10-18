cmake_minimum_required(VERSION 2.6)

project(game_text C)

set(CMAKE_VERBOSE_MAKEFILE on)
include(CTest)
enable_testing()

set(CMAKE_C_FLAGS "-std=c99 -g -Wall")
link_directories(${CMAKE_SOURCE_DIR})
add_executable(game_text game_text.c)
add_executable(game_test_pgodbert game_test_pgodbert.c)
add_executable(game_test_gtardiou game_test_gtardiou.c)
add_executable(game_test_ksenichault game_test_ksenichault.c)

target_link_libraries(game_text game -L.)
#target_link_libraries(game_test_pgodbert game -L.)

add_test(test_pgodbert_dummy ./game_test_pgodbert dummy)
#add_test(test_pgodbert_game_new ./game_test_pgodbert game_new)
#add_test(test_pgodbert_game_new_empty ./game_test_pgodbert game_new_empty)

add_test(test_gtardiou_dummy ./game_test_gtardiou dummy)
add_test(test_ksenichault_dummy ./game_test_ksenichault dummy)