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

void checkparams(cgame g, uint i, uint j)  // Checks if the coordinates passed in parameter of the function are within
                                           // the range of the grid (in order to avoid steping out of the grid)
{
  if (g->wrapping == false) {
    if (g == NULL || i > g->height || j > g->width) abort();
  }
}

// ********** CHECK POINTER **********

void checkPtr(void* ptr)  // Checks if the pointer is actually functional or unusable
{
  if (ptr == NULL) {
    fprintf(stderr, "not enough memory and/or bad argument");
    abort();
  }
}

// ********** CHANGE COORDINATES **********

uint* changecoords(int height, int width, int i, int j)  // This function handles the actual wrapping mathematical opperations,
                                                         // basically it changes the coordinates if they are out of the grid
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
  uint* tup = (uint*)malloc(2 * sizeof(uint));  // Here we send the new coordinates i and j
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

int game_get_number(cgame g, uint i, uint j)  // Just like Get Square, this function retrieves the square at
                                              // given coordinates, and translates its value to the associated number
{
  checkparams(g, i, j);

  // Change of coords if necessary and wrapping=TRUE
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

int game_get_next_square(cgame g, uint i, uint j, direction dir, uint dist)  // Retrieves the value of a square from an
                                                                             // initial one, and given direction and distance
{
  if (g == NULL || dist >= 3 || dist < 0) {
    abort();
  }

  // These arrays computes the value of i and j depending on the given direction and distance.
  // For instance with direction UP, we need to substract the distance to our coordinate i ( -> i - dist ),
  // whereas the coordinate j will not change ( -> j + 0 ).
  // The '+ 0' are useless but it helps understanding how these arrays work.
  int ival[] = { i - dist, i + dist, i + 0, i + 0 };
  int jval[] = { j + 0, j + 0, j - dist, j + dist };

  if (ival[dir] >= (g->height) || jval[dir] >= (g->width) || ival[dir] < 0 || jval[dir] < 0) {
    // The following instructions are executed if the computed coordinates are out of the grid
    if (!game_is_wrapping(g)) {
      return -1;
    }
    // Change of coords if wrapping=TRUE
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

int game_get_next_number(cgame g, uint i, uint j, direction dir, uint dist)  // Retrieves the number of an other square, given
                                                                             // an initial one, direction and distance
{
  checkparams(g, i, j);
  if (dist >= 3 || dist < 0) {
    abort();
  }

  // Gets the square value from get_next_square function, then translates it into its associated number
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

bool game_is_empty(cgame g, uint i, uint j)  // Checks if the given square is empty or not
{
  checkparams(g, i, j);

  // Change of coords if necessary and wrapping=TRUE
  if (g->wrapping == true && (i >= (g->height - 1) || j >= (g->width - 1))) {
    uint* tup = changecoords(g->height, g->width, i, j);
    i = tup[0];
    j = tup[1];
    free(tup);
  }

  square value = g->tab[i][j];
  if (value == S_EMPTY) return true;

  return false;
}

// ********** IS IMMUTABLE **********

bool game_is_immutable(cgame g, uint i, uint j)  // Checks if the given square is immutable or not
{
  checkparams(g, i, j);

  // Change of coords if necessary and wrapping=TRUE
  if (g->wrapping == true && (i >= (g->height - 1) || j >= (g->width - 1))) {
    uint* tup = changecoords(g->height, g->width, i, j);
    i = tup[0];
    j = tup[1];
    free(tup);
  }

  square value = g->tab[i][j];
  if (value == S_IMMUTABLE_ZERO || value == S_IMMUTABLE_ONE) return true;

  return false;
}

// ********** HAS ERROR **********

// The functions is_unique_row / col and row / col_is_full are used in the function has_error
// for a better legibility, we created those functions.

bool is_unique_row(cgame g, uint i)  // Checks if the given row (coordinate i) is unique or not
{
  for (int row = 0; row < g->height; row++) {
    if (i == row) continue;  // This line replaces an if condition such as " if (i != row) { ... } ", it helps readability
    int count = 0;
    for (int j = 0; j < g->width; j++) {
      if (game_get_number(g, i, j) == game_get_number(g, row, j)) {
        count++;  // Here we are incrementing count every time the numbers are equal at same incices in the two rows
      }
    }
    if (count == g->width) return false;
  }
  return true;
}

bool is_unique_col(cgame g, uint j)  // Checks if the given column (coordinate j) is unique or not
{
  for (int col = 0; col < g->width; col++) {
    if (j == col) continue;  // Just like above, it replaces an if condition for better readability
    int count = 0;
    for (int i = 0; i < g->height; i++) {
      if (game_get_number(g, i, j) == game_get_number(g, i, col)) {
        count++;  // Same, we are incrementing count every time the numbers are equal at same incices in the two columns
      }
    }
    if (count == g->height) return false;
  }
  return true;
}

bool row_is_full(cgame g, uint i)  // Checks if the given row is complete: if there are no EMPTY square
{
  for (int j = 0; j < g->width; j++) {
    if (game_is_empty(g, i, j)) return false;
  }
  return true;
}

bool col_is_full(cgame g, uint j)  // Checks if the given row is complete: if there are no EMPTY square
{
  for (int i = 0; i < g->height; i++) {
    if (game_is_empty(g, i, j)) return false;
  }
  return true;
}

int game_has_error(cgame g, uint i, uint j)  // This is the main has_error function
                                             // this function checks if the given square and its value can possibly
                                             // lead to an error, if it doesn't follow the rules of the game
{
  checkparams(g, i, j);
  if (i < 0 || j < 0) {
    abort();
  }

  if (game_is_empty(g, i, j)) {  // If the square is EMPTY, there is obviously no error possible
    return 0;
  }

  int valueX = game_get_number(g, i, j);

  // Here we check if there is not too much of a square value (ZERO or ONE) in a line (cptI) / row (cptJ)
  int cptI = 0;
  int cptJ = 0;

  for (int indexhei = 0; indexhei < g->height; indexhei++) {
    cptI += (game_get_number(g, indexhei, j) == valueX);  // Adds 1 to the count if the condition is true, 0 otherwise
  }
  for (int indexwid = 0; indexwid < g->width; indexwid++) {
    cptJ += (game_get_number(g, i, indexwid) == valueX);
  }
  if (cptI > g->height / 2 || cptJ > g->width / 2) {  // Checks if the count is larger than half of the height/width
    return ERROR_CODE;
  }

  // Here we check if there are three squares withe the same value in a row / column. There are 6 different cases to check.
  int valueY;
  int valueZ;
  // This array is the set of directions we use in the following loop
  direction dir[12] = { UP, UP, UP, DOWN, DOWN, DOWN, LEFT, LEFT, LEFT, RIGHT, RIGHT, RIGHT };
  int distY = 1;  // We set the distance of the 2nd square we need to get at  1  so that we won't have to modify it every time
  int distZ[6] = { 2, 1, 2, 2, 1, 2 };  // This is the set of distances we use to get the value of the 3rd square (in the loop)
  int cases = 0;                        // Cases is the number of cases we've already done. There are 6 to go
  int card = 0;                         // Card stands for cardinal. It is used to index two by two the array  dir

  for (; cases < 6; cases++) {
    // Computes the value (number) of the two squares next to the one given
    valueY = game_get_next_number(g, i, j, dir[card], distY);
    valueZ = game_get_next_number(g, i, j, dir[card + 1], distZ[cases]);

    // Finally we check here if the three squares are identical
    if (valueX == valueY && valueX == valueZ && valueY == valueZ) {
      return ERROR_CODE;
    }
    card += 2;
  }

  // Here we check if the row and column from the coordinates are unique if unique=TRUE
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

bool game_check_move(cgame g, uint i, uint j, square s)  // Checks if the play is legal or not
{
  if (g == NULL) {
    abort();
  }

  // Here we check if the given coordinates are correct
  if (i < 0 || j < 0) return false;

  if (g->wrapping == false && (i >= g->height || j >= g->width)) {
    return false;
  }

  // Change of coords if necessary and wrapping=TRUE
  if (g->wrapping == true && (i >= g->height || j >= g->width)) {
    uint* tup = changecoords(g->height, g->width, i, j);
    i = tup[0];
    j = tup[1];
    free(tup);
  }

  // If the coordinates are correct, we check if the square is not an IMMUTABLE one
  square value = g->tab[i][j];

  if (value == S_IMMUTABLE_ZERO || value == S_IMMUTABLE_ONE || s == S_IMMUTABLE_ZERO || s == S_IMMUTABLE_ONE) return false;

  return true;
}

// ********** PLAY MOVE **********

void game_play_move(game g, uint i, uint j, square s)
{
  checkparams(g, i, j);
  if (s != S_EMPTY && s != S_ONE && s != S_ZERO) {
    abort();
  }

  // Change of coords of i and j if necessary when wrapping=TRUE
  if (g->wrapping == true && (i >= (g->height - 1) || j >= (g->width - 1))) {
    uint* tup = changecoords(g->height, g->width, i, j);
    i = tup[0];
    j = tup[1];
    free(tup);
  }

  // Can't play if the square is an IMMUTABLE
  if (g->tab[i][j] == S_IMMUTABLE_ONE || g->tab[i][j] == S_IMMUTABLE_ONE) {
    abort();
  }

  // Allocates a new move and fill it with the previous square at the coords i, j
  move* m = (move*)malloc(sizeof(move));
  if (m == NULL) abort();

  m->i = i;
  m->j = j;
  m->squareBefore = game_get_square(g, i, j);

  // Adds the move to the queue of the previous moves, and clear the queue of the redo moves
  queue_push_tail(g->movments, m);
  queue_clear_full(g->wasted, free);

  // Plays the move
  game_set_square(g, i, j, s);
}

// ********** IS OVER **********

bool game_is_over(cgame g)
{
  if (g == NULL) abort();

  for (int i = 0; i < g->height; i++) {
    for (int j = 0; j < g->width; j++) {
      // If a square is empty or has error
      if (game_is_empty(g, i, j) || game_has_error(g, i, j) == ERROR_CODE) {
        return false;
      }

      // Tests if there is as much white as black on the line and column
      int valueX = game_get_number(g, i, j);
      int cptI = 0;
      int cptJ = 0;

      for (int indexhei = 0; indexhei < g->height; indexhei++) {
        cptI += (game_get_number(g, indexhei, j) == valueX);  // Adds 1 if true, 0 otherwise
      }
      for (int indexwid = 0; indexwid < g->width; indexwid++) {
        cptJ += (game_get_number(g, i, indexwid) == valueX);  // Adds 1 if true, 0 otherwise
      }
      if (cptI > g->height / 2 || cptJ > g->width / 2) {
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

  // Frees the grid
  for (int i = 0; i < game_nb_rows(g); i++) {
    for (int j = 0; j < game_nb_cols(g); j++) {
      if (game_get_square(g, i, j) != S_IMMUTABLE_ONE && game_get_square(g, i, j) != S_IMMUTABLE_ZERO) {
        game_set_square(g, i, j, S_EMPTY);  // If the square is not EMPTY and not IMMUTABLE, we replace it by an empty square
      }
    }
  }

  // Frees the queues
  if (!queue_is_empty(g->movments)) {
    queue_clear_full(g->movments, free);
  }
  if (!queue_is_empty(g->wasted)) {
    queue_clear_full(g->wasted, free);
  }
}
