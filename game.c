// #include "game.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// #include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"

#define ERROR_CODE -8000
#define MAXSIZE 10

// ********** CHECK PARAMETERS **********

void checkparams(cgame g, uint i, uint j)  // check if the coordinates passed in parameter of the function are within the range
                                           // of the grid (in order to avoid steping out of the grid)
{
  if (g->wrapping == false) {
    if (g == NULL || i > g->height || j > g->width) abort();
  }
}

// ********** CHECK POINTER **********

void checkPtr(void* ptr)
{
  if (ptr == NULL) {
    fprintf(stderr, "not enough memory and/or bad argument");
    abort();
  }
}

// ********** CHANGE COORDINATES **********

uint* changecoords(int height, int width, int i, int j)  // this function handle the actual wrapping mathematical opperations
{
  while (i >= height || j >= width) {
    if (i >= height) {
      i = abs(i - (height - 1)) - 1;
    }
    if (j >= width) {
      j = abs(j - (width - 1)) - 1;
    }
  }

  while (i < 0 || j < 0) {
    if (i < 0) {
      i = abs((height + i));
    }
    if (j < 0) {
      j = abs((width + j));
    }
  }
  uint* tup = (uint*)malloc(2 * sizeof(uint));
  tup[0] = i;
  tup[1] = j;
  return tup;
}

// ********** NEW **********

game game_new(square* squares)
{
  checkPtr(squares);

  game newGame = (game)calloc(1, sizeof(struct game_s));

  checkPtr(newGame);
  int size = DEFAULT_SIZE;
  newGame->height = size;
  newGame->width = size;
  newGame->wrapping = false;
  newGame->unique = false;
  newGame->wasted = queue_new();
  newGame->movments = queue_new();

  newGame->tab = (square**)calloc(size, sizeof(square*));

  checkPtr(newGame->tab);
  for (int i = 0; i < size; i++) {
    newGame->tab[i] = (square*)calloc(size, sizeof(square));
    checkPtr(newGame->tab[i]);
  }

  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      square s = squares[i * size + j];
      if (s < S_EMPTY || s > S_IMMUTABLE_ONE) abort();
      newGame->tab[i][j] = s;
    }
  }

  return newGame;
}

// ********** NEW EMPTY **********

game game_new_empty(void)
{
  square squareArray[DEFAULT_SIZE * DEFAULT_SIZE] = { S_EMPTY };
  game newGame = game_new(squareArray);

  return newGame;
}

// ********** COPY **********

game game_copy(cgame g)
{
  checkPtr((game)g);
  uint size = game_nb_cols(g) * game_nb_rows(g);
  square* squareArray = calloc(size, sizeof(square));
  game copy = game_new_ext(g->height, g->width, squareArray, g->wrapping, g->unique);
  free(squareArray);

  checkPtr(copy);

  for (int i = 0; i < copy->height; i++) {
    for (int j = 0; j < copy->width; j++) {
      copy->tab[i][j] = g->tab[i][j];
    }
  }

  return copy;
}

// ********** EQUAL **********

bool game_equal(cgame g1, cgame g2)
{
  if (g1 == NULL || g2 == NULL) abort();

  if (g1->height != g2->height || g1->width != g2->width) return false;

  for (int i = 0; i < g1->height; i++) {
    for (int j = 0; j < g1->width; j++) {
      if (g1->tab[i][j] != g2->tab[i][j]) return false;
    }
  }

  return true;
}

// ********** DELETE **********

void game_delete(game g)
{
  if (g == NULL) return;

  if (g->tab != NULL) {
    for (int i = 0; i < g->height; i++) {
      if (g->tab[i] != NULL) {
        free(g->tab[i]);
      }
    }
    free(g->tab);
  }

  queue_free_full(g->movments, free);
  queue_free_full(g->wasted, free);
  free(g);
}

// ********** SET SQUARE **********

void game_set_square(game g, uint i, uint j, square s)
{
  checkparams(g, i, j);
  if (s < S_EMPTY || s > S_IMMUTABLE_ONE) abort();

  g->tab[i][j] = s;
}

// ********** GET SQUARE **********

square game_get_square(cgame g, uint i, uint j)
{
  checkparams(g, i, j);

  if (g->wrapping == true && (i >= (g->height - 1) || j >= (g->width - 1))) {
    uint* tup = changecoords(g->height, g->width, i, j);
    i = tup[0];
    j = tup[1];
    free(tup);
  }
  return g->tab[i][j];
}

// ********** GET NUMBER **********

int game_get_number(cgame g, uint i, uint j)
{
  checkparams(g, i, j);

  if (g->wrapping == true && (i >= (g->height - 1) || j >= (g->width - 1))) {
    uint* tup = changecoords(g->height, g->width, i, j);
    i = tup[0];
    j = tup[1];
    free(tup);
  }

  square value = g->tab[i][j];
  if (value == S_IMMUTABLE_ZERO || value == S_ZERO) {
    return 0;
  }
  else if (value == S_IMMUTABLE_ONE || value == S_ONE) {
    return 1;
  }
  else {
    return -1;
  }
}

// ********** GET NEXT SQUARE **********

int game_get_next_square(cgame g, uint i, uint j, direction dir, uint dist)
{
  if (g == NULL || dist >= 3 || dist < 0) {
    abort();
  }
  int ival[] = { i - dist, i + dist, i + 0, i + 0 };
  int jval[] = { j + 0, j + 0, j - dist, j + dist };

  if (ival[dir] >= (g->height) || jval[dir] >= (g->width) || ival[dir] < 0 || jval[dir] < 0) {
    if (!game_is_wrapping(g)) {
      return -1;
    }
    if (game_is_wrapping(g)) {
      uint* tup = changecoords(g->height, g->width, ival[dir], jval[dir]);
      ival[dir] = tup[0];
      jval[dir] = tup[1];
      free(tup);
    }
  }

  return g->tab[ival[dir]][jval[dir]];
}

// ********** GET NEXT NUMBER **********

int game_get_next_number(cgame g, uint i, uint j, direction dir, uint dist)
{
  checkparams(g, i, j);
  if (dist >= 3 || dist < 0) {
    abort();
  }

  square value = game_get_next_square(g, i, j, dir, dist);

  if (value == S_IMMUTABLE_ZERO || value == S_ZERO) {
    return 0;
  }
  else if (value == S_IMMUTABLE_ONE || value == S_ONE) {
    return 1;
  }
  else {
    return -1;
  }
}

// ********** IS EMPTY **********

bool game_is_empty(cgame g, uint i, uint j)
{
  checkparams(g, i, j);

  if (g->wrapping == true && (i >= (g->height - 1) || j >= (g->width - 1))) {
    uint* tup = changecoords(g->height, g->width, i, j);
    i = tup[0];
    j = tup[1];
    free(tup);
  }

  square value = g->tab[i][j];

  if (value == S_EMPTY) {
    return true;
  }
  return false;
}

// ********** IS IMMUTABLE **********

bool game_is_immutable(cgame g, uint i, uint j)
{
  checkparams(g, i, j);

  if (g->wrapping == true && (i >= (g->height - 1) || j >= (g->width - 1))) {
    uint* tup = changecoords(g->height, g->width, i, j);
    i = tup[0];
    j = tup[1];
    free(tup);
  }

  square value = g->tab[i][j];

  if (value == S_IMMUTABLE_ZERO || value == S_IMMUTABLE_ONE) {
    return true;
  }
  return false;
}

// ********** HAS ERROR **********

bool is_unique_row(cgame g, uint i)
{
  for (int row = 0; row < g->height; row++) {
    int compteur = 0;
    if (i != row) {
      for (int j = 0; j < g->width; j++) {
        if (game_get_number(g, i, j) == game_get_number(g, row, j)) {
          compteur++;
        }
      }
      if (compteur == g->width) {
        return false;
      }
    }
  }
  return true;
}

bool is_unique_col(cgame g, uint j)
{
  for (int col = 0; col < g->width; col++) {
    int compteur = 0;
    if (j != col) {
      for (int i = 0; i < g->height; i++) {
        if (game_get_number(g, i, j) == game_get_number(g, i, col)) {
          compteur++;
        }
      }
      if (compteur == g->height) {
        return false;
      }
    }
  }
  return true;
}

bool row_is_full(cgame g, uint i)
{
  for (int j = 0; j < g->width; j++) {
    if (game_is_empty(g, i, j)) {
      return false;
    }
  }
  return true;
}

bool col_is_full(cgame g, uint j)
{
  for (int i = 0; i < g->height; i++) {
    if (game_is_empty(g, i, j)) {
      return false;
    }
  }
  return true;
}

int game_has_error(cgame g, uint i, uint j)
{
  checkparams(g, i, j);
  if (i < 0 || j < 0) {
    abort();
  }

  if (game_is_empty(g, i, j)) {
    return 0;
  }

  int valueX = game_get_number(g, i, j);
  int cptI = 0;
  int cptJ = 0;

  for (int indexhei = 0; indexhei < g->height; indexhei++) {
    cptI += (game_get_number(g, indexhei, j) == valueX);  // ajoute 1 si true, 0 sinon
  }
  for (int indexwid = 0; indexwid < g->width; indexwid++) {
    cptJ += (game_get_number(g, i, indexwid) == valueX);
  }
  if (cptI > g->height / 2 || cptJ > g->width / 2) {  // changé 3 par height ou width / 2 (game extended)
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

  if (game_is_unique(g)) {
    if (col_is_full(g, j)) {
      if (!is_unique_col(g, j)) {
        return ERROR_CODE;
      }
    }
    if (row_is_full(g, i)) {
      if (!is_unique_row(g, i)) {
        return ERROR_CODE;
      }
    }
  }

  return 0;
}

// ********** CHECK MOVE **********

bool game_check_move(cgame g, uint i, uint j, square s)
{
  if (g == NULL) {
    abort();
  }

  if (i < 0 || j < 0) return false;

  if (g->wrapping == true && (i >= g->height || j >= g->width)) {
    uint* tup = changecoords(g->height, g->width, i, j);
    i = tup[0];
    j = tup[1];
    free(tup);
  }

  if (g->wrapping == false && (i >= g->height || j >= g->width)) {
    return false;
  }

  square value = g->tab[i][j];

  if (value == S_IMMUTABLE_ZERO || value == S_IMMUTABLE_ONE || s == S_IMMUTABLE_ZERO || s == S_IMMUTABLE_ONE) {
    return false;
  }
  return true;
}

// ********** PLAY MOVE **********

void game_play_move(game g, uint i, uint j, square s)
{
  checkparams(g, i, j);
  if (s != S_EMPTY && s != S_ONE && s != S_ZERO) {
    abort();
  }
  if (g->wrapping == true && (i >= (g->height - 1) || j >= (g->width - 1))) {
    uint* tup = changecoords(g->height, g->width, i, j);
    i = tup[0];
    j = tup[1];
    free(tup);
  }
  if (g->tab[i][j] == S_IMMUTABLE_ONE || g->tab[i][j] == S_IMMUTABLE_ONE) {
    abort();
  }
  move* m = (move*)malloc(sizeof(move));
  if (m == NULL) abort();

  m->i = i;
  m->j = j;
  m->squareBefore = game_get_square(g, i, j);
  queue_push_tail(g->movments, m);
  game_set_square(g, i, j, s);
  queue_clear_full(g->wasted, free);
}

// ********** IS OVER **********

bool game_is_over(cgame g)
{
  if (g == NULL) abort();
  for (int i = 0; i < g->height; i++) {
    for (int j = 0; j < g->width; j++) {
      if (game_is_empty(g, i, j) || game_has_error(g, i, j) == ERROR_CODE) {
        return false;
      }
      int valueX = game_get_number(g, i, j);
      int cptI = 0;
      int cptJ = 0;

      for (int indexhei = 0; indexhei < g->height; indexhei++) {
        cptI += (game_get_number(g, indexhei, j) == valueX);  // ajoute 1 si true, 0 sinon
      }
      for (int indexwid = 0; indexwid < g->width; indexwid++) {
        cptJ += (game_get_number(g, i, indexwid) == valueX);
      }
      if (cptI > g->height / 2 || cptJ > g->width / 2) {  // changé 3 par height ou width / 2 (game extended)
        return false;
      }
    }
  }
  return true;
}

// ********** RESTART **********

void game_restart(game g)
{
  if (g == NULL) abort();
  for (int i = 0; i < g->height; i++) {
    for (int j = 0; j < g->width; j++) {
      if (g->tab[i][j] != S_IMMUTABLE_ONE && g->tab[i][j] != S_IMMUTABLE_ZERO) {
        g->tab[i][j] = S_EMPTY;
      }
    }
  }
  if (!queue_is_empty(g->movments)) {
    queue_clear_full(g->movments, free);
  }
  if (!queue_is_empty(g->wasted)) {
    queue_clear_full(g->wasted, free);
  }
}
