#include "game.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

struct game_s {
  square tab[DEFAULT_SIZE][DEFAULT_SIZE];
};

game game_new(square* squares) { return NULL; };

game game_new_empty(void) { return NULL; };

game game_copy(cgame g) { return NULL; };

bool game_equal(cgame g1, cgame g2) { return true; };

void game_delete(game g){};

void game_set_square(game g, uint i, uint j, square s){};

square game_get_square(cgame g, uint i, uint j) { return S_ZERO; };

int game_get_number(cgame g, uint i, uint j) { return 1; };

int game_get_next_square(cgame g, uint i, uint j, direction dir, uint dist) { return 1; };

int game_get_next_number(cgame g, uint i, uint j, direction dir, uint dist) { return 1; };

bool game_is_empty(cgame g, uint i, uint j) { return true; };

bool game_is_immutable(cgame g, uint i, uint j) { return true; };

int game_has_error(cgame g, uint i, uint j) { return 1; };

bool game_check_move(cgame g, uint i, uint j, square s) { return true; };

void game_play_move(game g, uint i, uint j, square s){};

bool game_is_over(cgame g) { return true; };

void game_restart(game g){};