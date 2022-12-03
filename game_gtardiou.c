#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"

/*           Have fun coding teammate o/          */

////////////////////////////////////////////////////////////////////////
struct game_s {
  square tab[DEFAULT_SIZE][DEFAULT_SIZE];
};

void checkparams(cgame g, uint i, uint j)
{
  if (g == NULL || i >= DEFAULT_SIZE || j >= DEFAULT_SIZE) {
    abort();
  }
}
////////////////////////////////////////////////////////////////////////




int game_get_number(cgame g, uint i, uint j)
{
  if (g == NULL || i >= DEFAULT_SIZE || j >= DEFAULT_SIZE) {
    abort();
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
  if (g == NULL || i >= DEFAULT_SIZE || j >= DEFAULT_SIZE) {
    abort();
  }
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
  if (g == NULL || i >= DEFAULT_SIZE || j >= DEFAULT_SIZE) {
    abort();
  }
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
  if (g == NULL || i >= DEFAULT_SIZE || j >= DEFAULT_SIZE) {
    abort();
  }

  square value = g->tab[i][j];

  if (value == S_EMPTY) {
    return true;
  }
  return false;
}

bool game_is_immutable(cgame g, uint i, uint j)
{
  if (g == NULL || i >= DEFAULT_SIZE || j >= DEFAULT_SIZE) {
    abort();
  }

  square value = g->tab[i][j];

  if (value == S_IMMUTABLE_ZERO || value == S_IMMUTABLE_ONE) {
    return true;
  }
  return false;
}

int game_has_error(cgame g, uint i, uint j)
{
  if (g == NULL || i >= DEFAULT_SIZE || j >= DEFAULT_SIZE) {
    abort();
  }

  bool empty = game_is_empty(g, i, j);
  bool immutable = game_is_immutable(g, i, j);
  if (empty == true || immutable == true) {
    return 0;
  }

  int valueX = game_get_number(g, i, j);
  int valueY;
  int valueZ;
  direction dir;

  dir = UP;
  valueY = game_get_next_number(g, i, j, dir, 1);
  valueZ = game_get_next_number(g, i, j, dir, 2);

  if (valueX == valueY && valueX == valueZ && valueY == valueZ) {
    return -8000;
  }

  dir = DOWN;
  valueZ = game_get_next_number(g, i, j, dir, 1);

  if (valueX == valueY && valueX == valueZ && valueY == valueZ) {
    return -8000;
  }

  dir = DOWN;
  valueY = game_get_next_number(g, i, j, dir, 1);
  valueZ = game_get_next_number(g, i, j, dir, 2);

  if (valueX == valueY && valueX == valueZ && valueY == valueZ) {
    return -8000;
  }

  dir = LEFT;
  valueY = game_get_next_number(g, i, j, dir, 1);
  valueZ = game_get_next_number(g, i, j, dir, 2);

  if (valueX == valueY && valueX == valueZ && valueY == valueZ) {
    return -8000;
  }

  dir = RIGHT;
  valueZ = game_get_next_number(g, i, j, dir, 1);

  if (valueX == valueY && valueX == valueZ && valueY == valueZ) {
    return -8000;
  }

  dir = RIGHT;
  valueY = game_get_next_number(g, i, j, dir, 1);
  valueZ = game_get_next_number(g, i, j, dir, 2);

  if (valueX == valueY && valueX == valueZ && valueY == valueZ) {
    return -8000;
  }

  return 0;
}

bool game_check_move(cgame g, uint i, uint j, square s)
{
  if (g == NULL) {
    abort();
  }
  square value = g->tab[i][j];

  if (value == S_IMMUTABLE_ZERO || value == S_IMMUTABLE_ONE || s == S_IMMUTABLE_ZERO || s == S_IMMUTABLE_ONE ||
      i >= DEFAULT_SIZE || j >= DEFAULT_SIZE) {
    return false;
  }
  return true;
}