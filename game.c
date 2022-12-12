
#include "game.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game_aux.h"

#define ERROR_CODE -8000

// struct game_s {
//   square tab[DEFAULT_SIZE][DEFAULT_SIZE];
// };
#include "game_struct.h"

void checkparams(cgame g, uint i, uint j)
{
  if (g == NULL || i >= DEFAULT_SIZE || j >= DEFAULT_SIZE) {
    abort();
  }
}

game game_new(square* squares)
{
  if (squares == NULL) abort();

  game newGame = (game)calloc(1, sizeof(struct game_s));

  if (newGame == NULL) abort();
  int size = DEFAULT_SIZE;

  newGame->tab = (square**)calloc(size, sizeof(square*));

  for(int i = 0; i<size; i++) {
    newGame->tab[i] = (square*)calloc(size, sizeof(square));
  }

  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      square s = squares[i * size + j];
      if (s < S_EMPTY || s > S_IMMUTABLE_ONE) abort();
      newGame->tab[i][j] = s;  // modified j*size + i en i*size+i
    }
  }

  return newGame;
}

game game_new_empty(void)
{
  game newGame = (game)calloc(1, sizeof(struct game_s));

  if (newGame == NULL) abort();
  int size = DEFAULT_SIZE;
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      newGame->tab[i][j] = S_EMPTY;
    }
  }

  return newGame;
}

game game_copy(cgame g)
{
  game copy = (game)calloc(1, sizeof(struct game_s));

  if (g == NULL || copy == NULL) abort();

  int size = DEFAULT_SIZE;
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      copy->tab[i][j] = g->tab[i][j];
    }
  }

  return copy;
}

bool game_equal(cgame g1, cgame g2)
{
  if (g1 == NULL || g2 == NULL) abort();

  int size = DEFAULT_SIZE;

  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      if (g1->tab[i][j] != g2->tab[i][j]) return false;
    }
  }

  return true;
}

void game_delete(game g)
{
  if (g != NULL) free(g);
}

void game_set_square(game g, uint i, uint j, square s)
{
  checkparams(g, i, j);
  if (s < S_EMPTY || s > S_IMMUTABLE_ONE) abort();

  g->tab[i][j] = s;
}

square game_get_square(cgame g, uint i, uint j)
{
  checkparams(g, i, j);  // Gab changed i>DEFAULT_SIZE for i>=DEFAULT_SIZE same for j

  return g->tab[i][j];
}

int game_get_number(cgame g, uint i, uint j)
{
  checkparams(g, i, j);

  square value = g->tab[i][j];

  if (value == S_EMPTY) {
    return -1;
  }
  else if (value == S_IMMUTABLE_ZERO || value == S_ZERO) {
    return 0;
  }
  else if (value == S_IMMUTABLE_ONE || value == S_ONE) {
    return 1;
  }
  else {
    abort();
  }
}

int game_get_next_square(cgame g, uint i, uint j, direction dir, uint dist)
{
  checkparams(g, i, j);
  if (dist >= 3) {
    abort();
  }

  square value;

  if (dir == UP || dir == DOWN) {
    if (dir == UP) {
      dist = -dist;
    }
    if (i + dist >= DEFAULT_SIZE) {
      return -1;
    }
    else {
      value = g->tab[i + dist][j];
      return value;
    }
  }
  else if (dir == LEFT || dir == RIGHT) {
    if (dir == LEFT) {
      dist = -dist;
    }
    if (j + dist >= DEFAULT_SIZE) {
      return -1;
    }
    else {
      value = g->tab[i][j + dist];
      return value;
    }
  }
  else {
    abort();
  }
}

int game_get_next_number(cgame g, uint i, uint j, direction dir, uint dist)
{
  checkparams(g, i, j);
  if (dist >= 3) {
    abort();
  }

  square value;
  if (dir == UP || dir == DOWN) {
    if (dir == UP) {
      dist = -dist;
    }
    if (i + dist >= DEFAULT_SIZE) {
      return -1;
    }
    else {
      value = g->tab[i + dist][j];
    }
  }
  else if (dir == LEFT || dir == RIGHT) {
    if (dir == LEFT) {
      dist = -dist;
    }
    if (j + dist >= DEFAULT_SIZE) {
      return -1;
    }
    else {
      value = g->tab[i][j + dist];
    }
  }

  if (value == S_EMPTY) {
    return -1;
  }
  else if (value == S_IMMUTABLE_ZERO || value == S_ZERO) {
    return 0;
  }
  else if (value == S_IMMUTABLE_ONE || value == S_ONE) {
    return 1;
  }
  else {
    abort();
  }
}

bool game_is_empty(cgame g, uint i, uint j)
{
  checkparams(g, i, j);

  square value = g->tab[i][j];

  if (value == S_EMPTY) {
    return true;
  }
  return false;
}

bool game_is_immutable(cgame g, uint i, uint j)
{
  checkparams(g, i, j);

  square value = g->tab[i][j];

  if (value == S_IMMUTABLE_ZERO || value == S_IMMUTABLE_ONE) {
    return true;
  }
  return false;
}

int game_has_error(cgame g, uint i, uint j)
{
  checkparams(g, i, j);

  if (i < 0 || j < 0) {
    abort();
  }

  bool empty = game_is_empty(g, i, j);
  if (empty == true) {
    return 0;
  }

  int valueX = game_get_number(g, i, j);
  int cptI = 0;
  int cptJ = 0;

  for (int index = 0; index < DEFAULT_SIZE; index++) {
    if (game_get_number(g, index, j) == valueX) {
      cptI += 1;
    }
    if (game_get_number(g, i, index) == valueX) {
      cptJ += 1;
    }
  }

  if (cptI > 3 || cptJ > 3) {
    return ERROR_CODE;
  }

  int valueY;
  int valueZ;
  direction dir[] = { UP, UP, UP, DOWN, DOWN, DOWN, LEFT, LEFT, LEFT, RIGHT, RIGHT, RIGHT };

  int distY = 1;
  int distZ[] = { 2, 1, 2, 2, 1, 2 };
  int cases = 0;
  int card = 0;

  for (; cases < 6; cases++) {
    valueY = game_get_next_number(g, i, j, dir[card], distY);
    valueZ = game_get_next_number(g, i, j, dir[card + 1], distZ[cases]);

    if (valueX == valueY && valueX == valueZ && valueY == valueZ) {
      return ERROR_CODE;
    }
    card += 2;
  }

  return 0;
}

bool game_check_move(cgame g, uint i, uint j, square s)
{
  if (g == NULL) {
    abort();
  }

  if (i >= DEFAULT_SIZE || j >= DEFAULT_SIZE || i < 0 || j < 0) return false;

  square value = g->tab[i][j];

  if (value == S_IMMUTABLE_ZERO || value == S_IMMUTABLE_ONE || s == S_IMMUTABLE_ZERO || s == S_IMMUTABLE_ONE) {
    return false;
  }
  return true;
}

void game_play_move(game g, uint i, uint j, square s)
{
  checkparams(g, i, j);
  if (s != S_EMPTY && s != S_ONE && s != S_ZERO) {
    abort();
  }
  if (g->tab[i][j] == S_IMMUTABLE_ONE || g->tab[i][j] == S_IMMUTABLE_ONE) {
    abort();
  }
  g->tab[i][j] = s;
}

bool game_is_over(cgame g)
{
  if (g == NULL) abort();
  int compt_h_zero = 0, compt_h_one = 0, compt_v_zero = 0, compt_v_one = 0;
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      if (g->tab[i][j] == S_EMPTY || game_has_error(g, i, j)) {
        return false;
      }
      compt_h_one+=(g->tab[i][j] == S_IMMUTABLE_ONE) || (g->tab[i][j] == S_ONE);
      compt_h_zero+=(g->tab[i][j] == S_IMMUTABLE_ZERO) || (g->tab[i][j] == S_ZERO;)
      compt_v_one+=(g->tab[j][i] == S_IMMUTABLE_ONE) || (g->tab[j][i] == S_ONE);
      compt_v_zero+=(g->tab[j][i] == S_IMMUTABLE_ZERO) || (g->tab[j][i] == S_ZERO);

    if (compt_h_one != compt_h_zero || compt_v_one != compt_v_zero) {
      return false;
    }
    compt_h_one = 0, compt_h_zero = 0, compt_v_one = 0, compt_v_zero = 0;
  }
  //ça marche peut-être pas
  return true;
}

void game_restart(game g)
{
  if (g == NULL) abort();
  for (int i = 0; i < g->width; i++) {
    for (int j = 0; j < g->heigth; j++) {
      if (g->tab[i][j] != S_IMMUTABLE_ONE && g->tab[i][j] != S_IMMUTABLE_ZERO) {
        g->tab[i][j] = S_EMPTY;
      }
    }
  }
  if (queue_is_empty(g->movments)){
    queue_free(g->movments);
  } //free wasted aussi?
  
}
