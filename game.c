#include "game.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct game_s {
  square tab[DEFAULT_SIZE][DEFAULT_SIZE];
};

game game_new(square* squares) {
  if (squares == NULL) abort();

  game newGame = (game)malloc(sizeof(struct game_s));

  if (newGame == NULL) abort();
  int size = DEFAULT_SIZE;
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      newGame->tab[i][j] = squares[j * size + i];
    }
  }

  return newGame;
}

game game_new_empty(void) {
  game newGame = (game)malloc(sizeof(struct game_s));

  if (newGame == NULL) abort();
  int size = DEFAULT_SIZE;
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      newGame->tab[i][j] = S_EMPTY;
    }
  }

  return newGame;
}

game game_copy(cgame g) {
  game copy = (game)malloc(sizeof(struct game_s));

  if (g == NULL || copy == NULL) abort();

  int size = DEFAULT_SIZE;
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      copy->tab[i][j] = g->tab[i][j];
    }
  }

  return copy;
}

bool game_equal(cgame g1, cgame g2) {
  if (g1 == NULL || g2 == NULL) abort();

  int size = DEFAULT_SIZE;

  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      if (g1->tab[i][j] != g2->tab[i][j]) return false;
    }
  }

  return true;
}

void game_delete(game g) {
  if (g != NULL) free(g);
}

void game_set_square(game g, uint i, uint j, square s) {
  if (g == NULL || i > DEFAULT_SIZE || j > DEFAULT_SIZE) abort();

  g->tab[i][j] = s;
}

square game_get_square(cgame g, uint i, uint j) {
  if (g == NULL || i > DEFAULT_SIZE || j > DEFAULT_SIZE) abort();

  return g->tab[i][j];
}

int game_get_number(cgame g, uint i, uint j) { return 1; }

int game_get_next_square(cgame g, uint i, uint j, direction dir, uint dist) { return 1; }

int game_get_next_number(cgame g, uint i, uint j, direction dir, uint dist) { return 1; }

bool game_is_empty(cgame g, uint i, uint j) { return true; }

bool game_is_immutable(cgame g, uint i, uint j) { return true; }

int game_has_error(cgame g, uint i, uint j) { return 1; }

bool game_check_move(cgame g, uint i, uint j, square s) { return true; }

void game_play_move(game g, uint i, uint j, square s) {}

bool game_is_over(cgame g) { return true; }

void game_restart(game g) {}