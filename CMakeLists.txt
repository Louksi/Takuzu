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

set(CMAKE_C_FLAGS "-Wall -O3 -std=c99")            # options de compilation génériques
set(CMAKE_C_FLAGS_DEBUG "-g -O0 --coverage")   # options de compilation en mode Debug
set(CMAKE_C_FLAGS_RELEASE "-O3")               # options de compilation en mode Release
link_directories(${CMAKE_SOURCE_DIR})

# *********** Game Executables ************

add_executable(game_text game_text.c)
add_executable(game_solve game_solve.c) #a changeeeeer

# *********** Graphic Interface Dependencies & Executables ************

## find SDL2
include(SDL2.cmake)
message(STATUS "SDL2 include dir: ${SDL2_ALL_INC}")
message(STATUS "SDL2 all libraries: ${SDL2_ALL_LIBS}")

## compilation rules
include_directories(${SDL2_ALL_INC})
add_executable(game_sdl game_sdl.c model.c)
target_link_libraries(game_sdl ${SDL2_ALL_LIBS} m)

## copy useful data files in build dir
set(src_dir "${CMAKE_CURRENT_SOURCE_DIR}/assets")
set(dst_dir "${CMAKE_CURRENT_BINARY_DIR}")

# Get a list of all files in the source directory
file(GLOB assets_files "${src_dir}/*.png")

# Copy each file to the destination directory
foreach(file ${assets_files})
    file(COPY "${file}" DESTINATION "${dst_dir}")
endforeach()

# *********** tests Executables ***********

add_executable(game_test_pgodbert game_test_pgodbert.c)
add_executable(game_test_gtardiou game_test_gtardiou.c)
add_executable(game_test_ksenichault game_test_ksenichault.c)
add_executable(game_test_ext game_test_ext.c)
add_executable(game_test_tools game_test_tools.c)

# *********** Libs linking ************

add_library(game game.c game_aux.c game_ext.c queue.c game_tools.c)
target_link_libraries(game_text game -L.)
target_link_libraries(game_solve game -L.)
target_link_libraries(game_test_pgodbert game -L.)
target_link_libraries(game_test_gtardiou game -L.)
target_link_libraries(game_test_ksenichault game -L.)
target_link_libraries(game_test_ext game -L.)
target_link_libraries(game_test_tools game -L.)
target_link_libraries(game_sdl game -L.)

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

# ************* Extended tests *************

add_test(test_game_new_ext ./game_test_ext new_ext)
add_test(test_game_new_empty_ext ./game_test_ext new_empty_ext)
add_test(test_game_nb_rows ./game_test_ext nb_rows)
add_test(test_game_nb_cols ./game_test_ext nb_cols)
add_test(test_game_wrapping ./game_test_ext wrapping)
add_test(test_game_unique ./game_test_ext unique)
add_test(test_game_undo ./game_test_ext undo)
add_test(test_game_redo ./game_test_ext redo)

# ************* Tools tests *************

add_test(test_game_load ./game_test_tools load)
add_test(test_game_save ./game_test_tools save)
add_test(test_game_solve ./game_test_tools solve)
add_test(test_game_nb_solutions ./game_test_tools nb_solutions)