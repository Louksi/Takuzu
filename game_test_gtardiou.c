#define __USE_GNU
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"

#define ERROR_CODE -8000

// ********** ASSERT **********

#define ASSERT(expr)                                                                  \
  do {                                                                                \
    if ((expr) == 0) {                                                                \
      fprintf(stderr, "[%s:%d] Assertion '%s' failed!\n", __FILE__, __LINE__, #expr); \
      abort();                                                                        \
    }                                                                                 \
  } while (0)

/* ********** TEST DUMMY ********** */

bool test_dummy() { return 1; }

//********** TEST GET NUMBER **********
// creates a new game default
// plays a ZERO move in (0,0)
// checks if the output of the function corresponds to a ZERO square
// deletes the created game and returns

bool test_game_get_number()
{
  game gtest = game_new_empty();
  ASSERT(gtest);
  bool result;

  square play = S_ZERO;
  uint i = 0, j = 0;
  game_set_square(gtest, i, j, play);

  if (game_get_number(gtest, i, j) == 0) {
    result = true;
  }
  else {
    result = false;
  }

  game_delete(gtest);
  return result;
}

//********** TEST GET NEXT SQUARE **********
// creates a new game default
// * sets a ZERO square in (0,0) and checks if the outputs of the 2 functions are equivalent
// * sets a ONE square in (0,0) and checks if the outputs of the 2 functions are equivalent
// * sets an EMPTY square in (0,0) and checks if the outputs of the 2 functions are equivalent
// * changes the direction and the distance so that the given position is out of the grid (UP) and checks if the output of the
// function is an error
// * changes the direction and the y coordinate so that the given position is out of the grid (DOWN) and checks if the output
// of the function is an error deletes the created game and returns

bool test_game_get_next_square()
{
  game gtestext1 = game_new_empty_ext(6, 4, false, false);
  ASSERT(gtestext1);
  game gtestext2 = game_new_empty_ext(6, 4, true, false);
  ASSERT(gtestext2);

  square playzero = S_ZERO;
  square playone = S_ONE;

  uint i = 1, j = 1;
  direction dir = RIGHT;
  int dist = 1;

  game_set_square(gtestext1, i, j, playzero);
  game_set_square(gtestext1, i, j + dist, playone);

  if (game_get_next_square(gtestext1, i, j, dir, dist) != game_get_square(gtestext1, i, j + dist)) {
    game_delete(gtestext1);
    return false;
  }

  j = 3;

  if (game_get_next_square(gtestext1, i, j, dir, dist) != -1) {
    game_delete(gtestext1);
    return false;
  }

  if (game_get_next_square(gtestext2, i, j, dir, dist) != game_get_square(gtestext2, i, j + dist)) {
    game_delete(gtestext2);
    return false;
  }

  dist = 2;
  i = 0;
  j = 0;
  dir = UP;

  if (game_get_next_square(gtestext1, i, j, dir, dist) != -1) {
    game_delete(gtestext1);
    return false;
  }

  if (game_get_next_square(gtestext2, i, j, dir, dist) != game_get_square(gtestext2, i - dist, j)) {
    game_delete(gtestext2);
    return false;
  }

  dir = LEFT;

  if (game_get_next_square(gtestext1, i, j, dir, dist) != -1) {
    game_delete(gtestext1);
    return false;
  }

  if (game_get_next_square(gtestext2, i, j, dir, dist) != game_get_square(gtestext2, i, j - dist)) {
    game_delete(gtestext2);
    return false;
  }

  i = 5;
  dir = DOWN;

  if (game_get_next_square(gtestext1, i, j, dir, dist) != -1) {
    game_delete(gtestext1);
    return false;
  }

  if (game_get_next_square(gtestext2, i, j, dir, dist) != game_get_square(gtestext2, i + dist, j)) {
    game_delete(gtestext2);
    return false;
  }

  /*
    // check wrapping corners
    i = 5;
    j = 3;
    dir = RIGHT;
    dist = 1;
    if (game_get_next_square(gtestext2, i, j, dir, dist) != game_get_square(gtestext2, i, j + dist)) {
      game_delete(gtestext2);
      return false;
    }

    i = 0;
    if (game_get_next_square(gtestext2, i, j, dir, dist) != game_get_square(gtestext2, i, j + dist)) {
      game_delete(gtestext2);
      return false;
    }

    j = 0;
    dir = LEFT;
    if (game_get_next_square(gtestext2, i, j, dir, dist) != game_get_square(gtestext2, i, j + dist)) {
      game_delete(gtestext2);
      return false;
    }

    i = 5;
    if (game_get_next_square(gtestext2, i, j, dir, dist) != game_get_square(gtestext2, i, j + dist)) {
      game_delete(gtestext2);
      return false;
    }
  */

  game_delete(gtestext1);
  game_delete(gtestext2);
  return true;
}

//********** TEST GET NEXT NUMBER **********
// creates a new game default
// * plays a ZERO move in (0,0) and checks if the outputs of the 2 functions are equivalent
// * plays a ONE move in (0,0) and checks if the outputs of the 2 functions are equivalent
// * plays an EMPTY move in (0,0) and checks if the output of the 2 functions are equivalent
// * changes the direction and the distance so that the given position is out of the grid (UP) and checks if the output of the
// function is an error
// * changes the direction and the y coordinate so that the given position is out of the grid (DOWN) and checks if the output
// of the function is an error deletes the created game and returns

bool test_game_get_next_number()
{
  game gtestext1 = game_new_empty_ext(6, 4, false, false);
  ASSERT(gtestext1);
  game gtestext2 = game_new_empty_ext(6, 4, true, false);
  ASSERT(gtestext2);

  square playzero = S_ZERO;
  square playone = S_ONE;

  uint i = 1, j = 1;
  direction dir = RIGHT;
  int dist = 1;

  game_set_square(gtestext1, i, j, playzero);
  game_set_square(gtestext1, i, j + dist, playone);

  if (game_get_next_number(gtestext1, i, j, dir, dist) != game_get_number(gtestext1, i, j + dist)) {
    game_delete(gtestext1);
    return false;
  }

  j = 3;

  if (game_get_next_number(gtestext1, i, j, dir, dist) != -1) {
    game_delete(gtestext1);
    return false;
  }

  if (game_get_next_number(gtestext2, i, j, dir, dist) != game_get_number(gtestext2, i, j + dist)) {
    game_delete(gtestext2);
    return false;
  }

  dist = 2;
  i = 0;
  j = 0;
  dir = UP;

  if (game_get_next_number(gtestext1, i, j, dir, dist) != -1) {
    game_delete(gtestext1);
    return false;
  }

  if (game_get_next_number(gtestext2, i, j, dir, dist) != game_get_number(gtestext2, i - dist, j)) {
    game_delete(gtestext2);
    return false;
  }

  dir = LEFT;

  if (game_get_next_number(gtestext1, i, j, dir, dist) != -1) {
    game_delete(gtestext1);
    return false;
  }

  if (game_get_next_number(gtestext2, i, j, dir, dist) != game_get_number(gtestext2, i, j - dist)) {
    game_delete(gtestext2);
    return false;
  }

  i = 5;
  dir = DOWN;

  if (game_get_next_number(gtestext1, i, j, dir, dist) != -1) {
    game_delete(gtestext1);
    return false;
  }

  if (game_get_next_number(gtestext2, i, j, dir, dist) != game_get_number(gtestext2, i + dist, j)) {
    game_delete(gtestext2);
    return false;
  }
  /*
    // check wrapping corners
    i = 5;
    j = 3;
    dir = RIGHT;
    dist = 1;
    if (game_get_next_number(gtestext2, i, j, dir, dist) != game_get_number(gtestext2, i, j + dist)) {
      game_delete(gtestext2);
      return false;
    }

    i = 0;
    if (game_get_next_number(gtestext2, i, j, dir, dist) != game_get_number(gtestext2, i, j + dist)) {
      game_delete(gtestext2);
      return false;
    }

    j = 0;
    dir = LEFT;
    if (game_get_next_number(gtestext2, i, j, dir, dist) != game_get_number(gtestext2, i, j + dist)) {
      game_delete(gtestext2);
      return false;
    }

    i = 5;
    if (game_get_next_number(gtestext2, i, j, dir, dist) != game_get_number(gtestext2, i, j + dist)) {
      game_delete(gtestext2);
      return false;
    }
  */

  game_delete(gtestext1);
  game_delete(gtestext2);
  return true;
}

//********** TEST IS EMPTY **********
// creates a new game default
// * sets an EMPTY square in (0,0) and checks if the output of the function is TRUE
// * sets a ONE square in (0,0) and checks if the output of the function is FALSE
// deletes the created game and returns

bool test_game_is_empty()
{
  game gtest = game_default();
  ASSERT(gtest);

  uint j = 0, i = 0;
  square play = S_EMPTY;
  game_set_square(gtest, i, j, play);

  bool answr = game_is_empty(gtest, i, j);

  if (answr == false) {
    game_delete(gtest);
    return false;
  }

  play = S_ZERO;
  game_set_square(gtest, i, j, play);

  bool answr2 = game_is_empty(gtest, i, j);

  if (answr2 == true) {
    game_delete(gtest);
    return false;
  }

  game_delete(gtest);
  return true;
}

//********** TEST IS IMMUTABLE **********
// creates a new game default
// * given the immutable square (0,2), checks if the output of the function is TRUE
// * changes the y coordinate so given the non-immutable square (0,0), checks if the output of the function is FALSE
// deletes the created game and returns

bool test_game_is_immutable()
{
  game gtest = game_default();
  ASSERT(gtest);

  uint j = 0, i = 2;
  bool answr = game_is_immutable(gtest, i, j);
  if (answr == false) {
    game_delete(gtest);
    return EXIT_FAILURE;
  }

  i = 0;
  bool answr2 = game_is_immutable(gtest, i, j);

  if (answr2 == true) {
    game_delete(gtest);
    return EXIT_FAILURE;
  }

  game_delete(gtest);
  return true;
}

//********** TEST HAS ERROR **********
// creates a new game default
// plays a ZERO move in (1,1)
// checks if the output of the function is an error (non-zero output)
// deletes the created game and returns

bool test_game_has_error()
{
  game gtestext1 = game_new_empty_ext(6, 4, false, false);
  ASSERT(gtestext1);

  square playzero = S_ZERO;
  square playone = S_ONE;

  game_set_square(gtestext1, 1, 1, playzero);
  game_set_square(gtestext1, 1, 2, playzero);
  game_set_square(gtestext1, 1, 3, playzero);
  game_set_square(gtestext1, 0, 3, playzero);
  game_set_square(gtestext1, 2, 3, playzero);
  /*
    game_set_square(gtestext1, 4, 0, playzero);
    game_set_square(gtestext1, 4, 1, playone);
    game_set_square(gtestext1, 4, 2, playzero);
    game_set_square(gtestext1, 4, 3, playzero);
  */

  if (game_has_error(gtestext1, 0, 0) == ERROR_CODE) {
    game_delete(gtestext1);
    return false;
  }

  if (game_has_error(gtestext1, 1, 1) != ERROR_CODE) {
    game_delete(gtestext1);
    return false;
  }

  if (game_has_error(gtestext1, 0, 3) != ERROR_CODE) {
    game_delete(gtestext1);
    return false;
  }

  /*
    printf(">haserror not same nb of w and b\n");

    if (game_has_error(gtestext1, 4, 0) != ERROR_CODE) {
      game_delete(gtestext1);
      return false;
    }
  */
  game_delete(gtestext1);

  game gtestext2 = game_new_empty_ext(6, 4, true, true);
  ASSERT(gtestext2);

  game_set_square(gtestext2, 1, 0, playzero);
  game_set_square(gtestext2, 1, 2, playzero);
  game_set_square(gtestext2, 1, 3, playzero);
  game_set_square(gtestext2, 0, 2, playzero);
  game_set_square(gtestext2, 4, 0, playzero);
  game_set_square(gtestext2, 4, 1, playone);
  game_set_square(gtestext2, 4, 2, playzero);
  game_set_square(gtestext2, 4, 3, playone);
  game_set_square(gtestext2, 5, 0, playzero);
  game_set_square(gtestext2, 5, 1, playone);
  game_set_square(gtestext2, 5, 2, playzero);
  game_set_square(gtestext2, 5, 3, playone);

  if (game_has_error(gtestext2, 1, 0) != ERROR_CODE) {
    game_delete(gtestext2);
    return false;
  }

  if (game_has_error(gtestext2, 0, 2) != ERROR_CODE) {
    game_delete(gtestext2);
    return false;
  }

  if (game_has_error(gtestext2, 4, 0) != ERROR_CODE) {
    game_delete(gtestext2);
    return false;
  }

  game_delete(gtestext2);
  return true;
}

//********** TEST CHECK MOVE **********
// creates a new game default
// * plays a ZERO move in (4,1) and checks if the output of the function is TRUE
// * plays a ZERO move in (5,5) and checks if the output of the function is FALSE
// deletes the created game and returns

bool test_game_check_move()
{
  game gtestext1 = game_new_empty_ext(4, 4, false, false);
  ASSERT(gtestext1);

  game gtestext2 = game_new_empty_ext(4, 4, true, false);
  ASSERT(gtestext2);

  uint i = 9, j = 9;
  square play = S_ONE;

  if (game_check_move(gtestext1, i, j, play) != false) {
    game_delete(gtestext1);
    return false;
  }

  if (game_check_move(gtestext2, i, j, play) != true) {
    game_delete(gtestext1);
    return false;
  }

  i = 0, j = 1;
  square playimmut = S_IMMUTABLE_ONE;
  game_set_square(gtestext1, i, j, playimmut);

  if (game_check_move(gtestext1, i, j, play) != false) {
    game_delete(gtestext1);
    return false;
  }

  i = 3;

  if (game_check_move(gtestext1, i, j, playimmut) != false) {
    game_delete(gtestext1);
    return false;
  }

  game_delete(gtestext1);
  game_delete(gtestext2);
  return true;
}

// ********** USAGE **********
// displays the usage if you gave wrong arguments to the program
// and then exits the program

void usage(int argc, char* argv[])
{
  fprintf(stderr, "Usage: %s <testname> [<...>]\n", argv[0]);
  exit(EXIT_FAILURE);
}

// ********** MAIN ROUTINE **********
// depending on the input you give the program, this main routine tests one of those functions
// if your test isn't working as it should, then the program exits in a failure
// otherwise, if there's no problem, it ends in a success (your test is successful)

int main(int argc, char* argv[])
{
  if (argc != 2) usage(argc, argv);

  // start test
  fprintf(stderr, "=> Start test \"%s\"\n", argv[1]);

  bool ok = false;

  if (strcmp("dummy", argv[1]) == 0) {
    ok = test_dummy();
  }

  else if (strcmp("game_get_number", argv[1]) == 0) {
    ok = test_game_get_number();
  }

  else if (strcmp("game_get_next_square", argv[1]) == 0) {
    ok = test_game_get_next_square();
  }

  else if (strcmp("game_get_next_number", argv[1]) == 0) {
    ok = test_game_get_next_number();
  }

  else if (strcmp("game_is_empty", argv[1]) == 0) {
    ok = test_game_is_empty();
  }

  else if (strcmp("game_is_immutable", argv[1]) == 0) {
    ok = test_game_is_immutable();
  }

  else if (strcmp("game_has_error", argv[1]) == 0) {
    ok = test_game_has_error();
  }

  else if (strcmp("game_check_move", argv[1]) == 0) {
    ok = test_game_check_move();
  }

  else {
    fprintf(stderr, "Error: test \"%s\" not found!\n", argv[1]);
    exit(EXIT_FAILURE);
  }

  // print test result
  if (ok) {
    fprintf(stderr, "Test \"%s\" finished: SUCCESS\n", argv[1]);
    return EXIT_SUCCESS;
  }
  else {
    fprintf(stderr, "Test \"%s\" finished: FAILURE\n", argv[1]);
    return EXIT_FAILURE;
  }
}
