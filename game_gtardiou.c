#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"

/*           Have fun coding teammate o/          */

void checkparams(cgame g, uint i, uint j) {
  if (g == NULL || i >= DEFAULT_SIZE || j >= DEFAULT_SIZE) {
    exit(EXIT_FAILURE);
  }
}

int game_get_number(cgame g, uint i, uint j) {
  // return 1;

  checkparams(g, i, j);

  square value = g->[i][j];

  switch (value) {
    case S_EMPTY:
      return -1;
    case S_IMMUTABLE_ZERO:
    case S_ZERO:
      return 0;
    case S_IMMUTABLE_ONE:
    case S_ONE:
      return 1;
  }

  /*
    char strvalue= str(value);
    int answr[5]= {["S_EMPTY"] = -1, ["S_IMMUTABLE_ONE"] = 1, ["S_ONE"] = 1, ["S_IMMUTABLE_ZERO"]= 0, ["S_ZERO"] = 0};
    return answr[strvalue];
  */
}

int game_get_next_square(cgame g, uint i, uint j, direction dir, uint dist) {
  // return 1;

  checkparams(g, i, j);
  if (dist >= 3) {
    exit(EXIT_FAILURE);
  }

  if (dir == UP || dir == DOWN) {
    if (j + dist < 0 || j + dist > DEFAULT_SIZE - 1) {
      return -1;
    }
    else {
      square value = g->[i][j + dist];
      return value;
    }
  }

  if (dir == LEFT || dir == RIGHT) {
    if (i + dist < 0 || i + dist > DEFAULT_SIZE - 1) {
      return -1;
    }
    else {
      square value = g->[i + dist][j];
      return value;
    }
  }
}

int game_get_next_number(cgame g, uint i, uint j, direction dir, uint dist) {
  // return 1;

  checkparams(g, i, j);
  if (dist >= 3) {
    exit(EXIT_FAILURE);
  }

  if (dir == UP || dir == DOWN) {
    if (j + dist < 0 || j + dist > DEFAULT_SIZE) {
      return -1;
    }
    else {
      square value = g->[i][j + dist];
    }
  }

  if (dir == LEFT || dir == RIGHT) {
    if (i + dist < 0 || i + dist > DEFAULT_SIZE) {
      return -1;
    }
    else {
      square value = g->[i + dist][j];
    }
  }

  switch (value) {
    case S_EMPTY:
      return -1;
    case S_IMMUTABLE_ZERO:
    case S_ZERO:
      return 0;
    case S_IMMUTABLE_ONE:
    case S_ONE:
      return 1;
  }
  /*
    int answr[5] = {S_EMPTY = -1, S_IMMUTABLE_ONE = 1, S_ONE = 1, S_IMMUTABLE_ZERO = 0, S_ZERO = 0};
    return answr[value];
  */
}

bool game_is_empty(cgame g, uint i, uint j) {
  // return true;

  checkparams(g, i, j);

  square value = g->[i][j];

  if (value == S_EMPTY) {
    return true;
  }
  return false;
}

bool game_is_immutable(cgame g, uint i, uint j) {
  // return true;

  checkparams(g, i, j);

  square value = g->[i][j];

  if (value == S_IMMUTABLE_ZERO || value == S_IMMUTABLE_ONE) {
    return true;
  }
  return false;
}

int game_has_error(cgame g, uint i, uint j) {
  // return 1;

  checkparams(g, i, j);

  game gsol = game_default_solution();
  square valsol = gsol->[i][j];

  square value = g->[i][j];

  if (value != valsol) {
    return -8000;
  }
  return 0;
}

bool game_check_move(cgame g, uint i, uint j, square s) {
  // return true;

  if (g == NULL) {
    exit(EXIT_FAILURE);
  }

  square value = g->[i][j];

  if (value == S_IMMUTABLE_ZERO || value == S_IMMUTABLE_ONE || s == S_IMMUTABLE_ZERO || s == S_IMMUTABLE_ONE || i >= DEFAULT_SIZE || j >= DEFAULT_SIZE) {
    return false;
  }
  return true;
}