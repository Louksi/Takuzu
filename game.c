#include "game.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"

#define ERROR_CODE -8000
#define MAXSIZE 10

void checkparams(cgame g, uint i, uint j)
{
  if (g->wrapping == false) {
    if (g == NULL || i > g->height || j > g->width) abort();
  }
}

uint* changecoords(int height, int width, int i, int j)
{
  while (i >= height || j >= width) {
    if (i >= height) {
      i = abs(i - (height - 1)) - 1;  // added -1 parce que sinon ça correspondait pas
    }
    if (j >= width) {
      j = abs(j - (width - 1)) - 1;  // same here
    }
  }

  while (i < 0 || j < 0) {
    if (i < 0) {
      i = abs((height + i));
    }
    if (j < 0) {
      j = abs((width + j));  // same here
    }
  }
  uint* tup = (uint*)malloc(2 * sizeof(uint));
  tup[0] = i;
  tup[1] = j;
  return tup;
}
/*
uint* changecoords(uint height, uint width, uint i, uint j)
{
  while (i >= height || j >= width) {
    if (j >= width && (i == height || i == 0)) {
      i = abs(i - height);
      j = abs(j - width);
    }
    if (i >= height && (i != height || i != 0)) {
      i = abs(i - (height - 1)) - 1;  // added -1 parce que sinon ça correspondait pas
    }
    if (j >= width && (i != height || i != 0)) {
      j = abs(j - (width - 1)) - 1;  // same here
    }
  }
  while (i < 0 || j < 0) {
    if (j < width && (i == height || i == 0)) {
      i = abs(i - height + 1);
      j = abs(j + width);
    }
    if (i < 0 && (i != height || i != 0)) {
      i = abs((height - i));  // added -1 parce que sinon ça correspondait pas
    }
    if (j < 0 && (i != height || i != 0)) {
      j = abs((width - j));  // same here
    }
  }
  uint* tup = (uint*)malloc(2 * sizeof(uint));
  tup[0] = i;
  tup[1] = j;
  return tup;
}
*/

struct move {
  uint i;
  uint j;
  square squareBefore;
  square squarePlayed;
};
typedef struct move move;

void checkPtr(void* ptr)
{
  if (ptr == NULL) {
    fprintf(stderr, "not enough memory and/or bad argument");
    abort();
  }
}

game game_new(square* squares)
{
  checkPtr(squares);

  game newGame = (game)calloc(1, sizeof(struct game_s));

  checkPtr(newGame);
  int size = DEFAULT_SIZE;
  newGame->height = size;
  newGame->width = size;
  newGame->wrapping = true;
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
      newGame->tab[i][j] = s;  // modified j*size + i en i*size+i
    }
  }

  return newGame;
}

game game_new_empty(void)
{
  square squareArray[DEFAULT_SIZE * DEFAULT_SIZE] = { S_EMPTY };
  game newGame = game_new(squareArray);

  return newGame;
}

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

bool game_equal(cgame g1, cgame g2)
{
  if (g1 == NULL || g2 == NULL) abort();

  if (g1->height != g2->height || g1->width != g2->width) return false;

  for (int i = 0; i < g1->height;
       i++) {  // might have to inverse width and height later in case I made an oopsy and it doesn't work
    for (int j = 0; j < g1->width; j++) {
      if (g1->tab[i][j] != g2->tab[i][j]) return false;
    }
  }

  return true;
}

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

void game_set_square(game g, uint i, uint j, square s)
{
  checkparams(g, i, j);
  if (s < S_EMPTY || s > S_IMMUTABLE_ONE) abort();

  g->tab[i][j] = s;
}

square game_get_square(cgame g, uint i, uint j)
{
  checkparams(g, i, j);

  if (g->wrapping == true && (i >= g->height || j >= g->width)) {
    uint* tup = changecoords(g->height, g->width, i, j);
    i = tup[0];
    j = tup[1];
    free(tup);
  }

  return g->tab[i][j];
}

int game_get_number(cgame g, uint i, uint j)
{
  checkparams(g, i, j);

  if (g->wrapping == true && (i >= g->height || j >= g->width)) {
    uint* tup = changecoords(g->height, g->width, i, j);
    i = tup[0];
    j = tup[1];
    free(tup);
  }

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
  if (dist >= 3 || dist < 0) {
    abort();
  }

  int ival[] = { i - dist, i + dist, i + 0, i + 0 };
  int jval[] = { j + 0, j + 0, j - dist, j + dist };
  // printf("%d %d %d %d\n", ival[dir] >= (g->height - 1), jval[dir] >= (g->width - 1), ival[dir] < 0, jval[dir] < 0);
  if (ival[dir] >= (g->height - 1) || jval[dir] >= (g->width - 1) || ival[dir] < 0 || jval[dir] < 0) {
    if (g->wrapping == false) {
      return -1;
    }
    else if (g->wrapping == true) {
      uint* tup = changecoords(g->height, g->width, ival[dir], jval[dir]);
      ival[dir] = tup[0];
      jval[dir] = tup[1];
      free(tup);
    }
  }
  return g->tab[ival[dir]][jval[dir]];
}

int game_get_next_number(cgame g, uint i, uint j, direction dir, uint dist)
{
  checkparams(g, i, j);
  if (dist >= 3 || dist < 0) {
    abort();
  }

  square value = game_get_next_square(g, i, j, dir, dist);
  if (value == S_EMPTY || value == -1) {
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

  if (g->wrapping == true && (i >= g->height || j >= g->width)) {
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

bool game_is_immutable(cgame g, uint i, uint j)
{
  checkparams(g, i, j);

  if (g->wrapping == true && (i >= g->height || j >= g->width)) {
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

bool is_unique_row(cgame g, uint i)
{
  for (int row = 0; row < g->height; row++) {
    int compteur = 0;
    if (i != row) {
      for (int j = 0; j < g->width; j++) {
        if (g->tab[i][j] == g->tab[row][j]) {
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
        if (g->tab[i][j] == g->tab[i][col]) {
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
  // TEST PARAMETRES
  checkparams(g, i, j);
  if (i < 0 || j < 0) {
    abort();
  }

  // TEST VIDE
  if (game_is_empty(g, i, j)) {
    return 0;
  }

  // TEST 3 A LA SUITE
  int valueX = game_get_number(g, i, j);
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

  // UNIQUE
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
  if (g->wrapping == false &&
      (i >= g->height || j >= g->width)) {  // added this condition bc otherwise, we're out of the grid, no good
    return false;
  }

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
  if (g->wrapping == true && (i >= g->height || j >= g->width)) {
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
  queue_clear(g->wasted);
  m->i = i;
  m->j = j;
  m->squareBefore = game_get_square(g, i, j);
  m->squarePlayed = s;
  // free(g->wasted);
  queue_push_tail(g->movments, m);
  g->tab[i][j] = s;
}

bool game_is_over(cgame g)
{
  if (g == NULL) abort();
  for (int i = 0; i < g->height; i++) {
    for (int j = 0; j < g->width; j++) {
      if (game_has_error(g, i, j) == ERROR_CODE) {
        return false;
      }
      int valueX = game_get_number(g, i, j);
      int cptI = 0;
      int cptJ = 0;

      // modif kimia (le prof m'a dit qu'un truc comme ça ça marchait)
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
  // ça marche peut-être pas
  /*
  // modif kimia (le prof m'a dit qu'un truc comme ça ça marchait)

  // int cptI = 0;
  // int cptJ = 0;

  for (int indexhei = 0; indexhei < g->height; indexhei++) {
    cptI += (game_get_number(g, indexhei, j) == valueX);  // ajoute 1 si true, 0 sinon
  }
  for (int indexwid = 0; indexwid < g->width; indexwid++) {
    cptJ += (game_get_number(g, i, indexwid) == valueX);
  }

  if (cptI > g->height / 2 || cptJ > g->width / 2) {  // changé 3 par height ou width / 2 (game extended)
    return ERROR_CODE;
  }
  */
  return true;
}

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
  while (!queue_is_empty(g->movments)) {
    queue_pop_tail(g->movments);
  }
  while (!queue_is_empty(g->wasted)) {
    queue_pop_tail(g->wasted);
  }
}
