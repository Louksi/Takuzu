#|****************************************************|
#|****** Group 04F's super sick CMakeConifg :) *******|
#|* Please make sure to comment any line not in use! *|
#|******* Cuz it may fuck up the build process *******|
#|****************************************************|

#*********** CMake Setup ***********

cmake_minimum_required(VERSION 2.6)

project(game_text C)

set(CMAKE_VERBOSE_MAKEFILE on)
include(CTest)
enable_testing()

set(CMAKE_C_FLAGS "-std=c99 -g -Wall")
link_directories(${CMAKE_SOURCE_DIR})

# *********** Game Executables ************

add_executable(game_text game_text.c)

# *********** tests Executables ***********

add_executable(game_test_pgodbert game_test_pgodbert.c)
add_executable(game_test_gtardiou game_test_gtardiou.c)
add_executable(game_test_ksenichault game_test_ksenichault.c)
#add_executable(game_pgodbert game_pgodbert.c)
#add_executable(game_gtardiou game_gtardiou.c)
#add_executable(game_ksenichault game_ksenichault.c)

# *********** Libs linking ************

add_library(game game.c game_aux.c game_ext.c)
target_link_libraries(game_text game -L.)
target_link_libraries(game_test_pgodbert game -L.)
target_link_libraries(game_test_gtardiou game -L.)
target_link_libraries(game_test_ksenichault game -L.)

#target_link_libraries(game_pgodbert game -L.)
#target_link_libraries(game_gtardiou game -L.)
#target_link_libraries(game_ksenichault game -L.)

# ************* Pol tests *************

add_test(test_pgodbert_dummy ./game_test_pgodbert dummy)
add_test(test_pgodbert_game_new ./game_test_pgodbert game_new)
add_test(test_pgodbert_game_new_empty ./game_test_pgodbert game_new_empty)
add_test(test_pgodbert_game_copy ./game_test_pgodbert game_copy)
add_test(test_pgodbert_game_equal ./game_test_pgodbert game_equal)
add_test(test_pgodbert_game_delete ./game_test_pgodbert game_delete)
add_test(test_pgodbert_game_set_square ./game_test_pgodbert game_set_square)
add_test(test_pgodbert_game_get_square ./game_test_pgodbert game_get_square)

# ************* Gabb tests *************

add_test(test_gtardiou_dummy ./game_test_gtardiou dummy)
add_test(test_gtardiou_game_get_number ./game_test_gtardiou game_get_number)
add_test(test_gtardiou_game_get_next_square ./game_test_gtardiou game_get_next_square)
add_test(test_gtardiou_game_get_next_number ./game_test_gtardiou game_get_next_number)
add_test(test_gtardiou_game_is_empty ./game_test_gtardiou game_is_empty)
add_test(test_gtardiou_game_is_immutable ./game_test_gtardiou game_is_immutable)
add_test(test_gtardiou_game_has_error ./game_test_gtardiou game_has_error)
add_test(test_gtardiou_game_check_move ./game_test_gtardiou game_check_move)

# ************* Kimiax tests *************

add_test(test_ksenichault_dummy ./game_test_ksenichault dummy)
add_test(test_ksenichault_play_move ./game_test_ksenichault play_move)
add_test(test_ksenichault_is_over ./game_test_ksenichault is_over)
add_test(test_ksenichault_restart ./game_test_ksenichault restart)
add_test(test_ksenichault_print ./game_test_ksenichault print)
add_test(test_ksenichault_default ./game_test_ksenichault default)
add_test(test_ksenichault_default_solution ./game_test_ksenichault default_solution)



# ************* Pol functions *************

# ************* Gabb functions *************

# ************* Kimiax functions *************