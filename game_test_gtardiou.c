#define __USE_GNU
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"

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
  game gtest = game_default();
  ASSERT(gtest);

  square play = S_ZERO;
  uint j = 0, i = 0;
  game_play_move(gtest, i, j, play);

  int answr = game_get_number(gtest, i, j);

  if (answr != 0) {
    game_delete(gtest);
    return false;
  }

  uint size_ext=3;
  bool wrapAndUniq=true;
  game gexttest= game_new_empty_ext(size_ext,size_ext, wrapAndUniq, wrapAndUniq);
  ASSERT(gexttest);
  game_play_move(gexttest, i, j, play);

  answr= game_get_number(gexttest, i, j);

  if (answr!=0){
    game_delete(gexttest);
    return false;
  }

  game_delete(gtest);
  game_delete(gexttest);
  return true;
}

//********** TEST GET NEXT SQUARE **********
// creates a new game default
// * sets a ZERO square in (0,0) and checks if the outputs of the 2 functions are equivalent
// * sets a ONE square in (0,0) and checks if the outputs of the 2 functions are equivalent
// * sets an EMPTY square in (0,0) and checks if the outputs of the 2 functions are equivalent
// * changes the direction and the distance so that the given position is out of the grid (UP) and checks if the output of the
// function is an error
// * changes the direction and the y coordinate so that the given position is out of the grid (DOWN) and checks if the output of
// the function is an error deletes the created game and returns

bool test_game_get_next_square()
{
  game gtest = game_default();
  ASSERT(gtest);

  uint size_ext=3;
  bool wrapAndUniq=true;
  game gexttest= game_new_empty_ext(size_ext,size_ext, wrapAndUniq, wrapAndUniq);
  ASSERT(gexttest);

  uint j = 0, i = 0;
  direction dir = DOWN;
  square play = S_ZERO;
  int dist = 0;
  game_set_square(gtest, i + dist, j, play);
  game_set_square(gexttest, i, j, play);

  if (game_get_next_square(gtest, i, j, dir, dist) != game_get_square(gtest, i + dist, j)) {
    game_delete(gtest);
    return false;
  }
  if (game_get_next_square(gexttest, i, j, dir, dist) != game_get_square(gexttest, i + dist, j)) {
    game_delete(gexttest);
    return false;
  }

  play = S_ONE;
  game_set_square(gtest, i + dist, j, play);
  game_set_square(gexttest, i + dist, j, play);

  if (game_get_next_square(gtest, i, j, dir, dist) != game_get_square(gtest, i + dist, j)) {
    game_delete(gtest);
    return false;
  }
  if (game_get_next_square(gexttest, i, j, dir, dist) != game_get_square(gexttest, i + dist, j)) {
    game_delete(gexttest);
    return false;
  }

  play = S_EMPTY;
  game_set_square(gtest, i + dist, i, play);
  game_set_square(gexttest, i + dist, i, play);

  if (game_get_next_square(gtest, i, j, dir, dist) != game_get_square(gtest, i + dist, j)) {
    game_delete(gtest);
    return false;
  }
  if (game_get_next_square(gexttest, i, j, dir, dist) != game_get_square(gexttest, i + dist, j)) {
    game_delete(gexttest);
    return false;
  }

  dir = UP;
  dist = 1;

  if (game_get_next_square(gtest, i, j, dir, dist) != -1) {
    game_delete(gtest);
    return false;
  }

  dir = DOWN;
  uint iout = DEFAULT_SIZE - 1;

  if (game_get_next_square(gtest, iout, j, dir, dist) != -1) {
    game_delete(gtest);
    return false;
  }

  game_delete(gexttest);
  game_delete(gtest);
  return true;
}

//********** TEST GET NEXT NUMBER **********
// creates a new game default
// * plays a ZERO move in (0,0) and checks if the outputs of the 2 functions are equivalent
// * plays a ONE move in (0,0) and checks if the outputs of the 2 functions are equivalent
// * plays an EMPTY move in (0,0) and checks if the output of the 2 functions are equivalent
// * changes the direction and the distance so that the given position is out of the grid (UP) and checks if the output of the
// function is an error
// * changes the direction and the y coordinate so that the given position is out of the grid (DOWN) and checks if the output of
// the function is an error deletes the created game and returns

bool test_game_get_next_number()
{
  game gtest = game_default();
  ASSERT(gtest);

  uint j = 0, i = 0;
  direction dir = DOWN;
  square play = S_ZERO;
  int dist = 0;
  game_play_move(gtest, i + dist, j, play);

  if (game_get_next_number(gtest, i, j, dir, dist) != game_get_number(gtest, i + dist, j)) {
    game_delete(gtest);
    return false;
  }

  play = S_ONE;
  game_play_move(gtest, i + dist, j, play);

  if (game_get_next_number(gtest, i, j, dir, dist) != game_get_number(gtest, i + dist, j)) {
    game_delete(gtest);
    return false;
  }

  play = S_EMPTY;
  game_play_move(gtest, i + dist, j, play);

  if (game_get_next_number(gtest, i, j, dir, dist) != -1) {
    game_delete(gtest);
    return false;
  }

  dir = UP;
  dist = 1;

  if (game_get_next_number(gtest, i, j, dir, dist) != -1) {
    game_delete(gtest);
    return false;
  }

  dir = DOWN;
  uint iout = DEFAULT_SIZE - 1;

  if (game_get_next_number(gtest, iout, j, dir, dist) != -1) {
    game_delete(gtest);
    return false;
  }

  game_delete(gtest);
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
  game gtest = game_default();
  ASSERT(gtest);

  uint j = 1, i = 1;
  square play = S_ZERO;
  game_play_move(gtest, i, j, play);

  int answr = game_has_error(gtest, i, j);

  if (answr != 0) {
    game_delete(gtest);
    return true;
  }

  game_delete(gtest);
  return false;
}

//********** TEST CHECK MOVE **********
// creates a new game default
// * plays a ZERO move in (4,1) and checks if the output of the function is TRUE
// * plays a ZERO move in (5,5) and checks if the output of the function is FALSE
// deletes the created game and returns

bool test_game_check_move()
{
  game gtest = game_default();
  ASSERT(gtest);

  uint j = 4, i = 1;
  square play = S_ZERO;
  game_play_move(gtest, i, j, play);

  bool answr = game_check_move(gtest, i, j, play);

  if (answr == false) {
    return false;
  }

  j = 5, i = 5;
  bool answr2 = game_check_move(gtest, i, j, play);

  if (answr2 == true) {
    game_delete(gtest);
    return false;
  }

  game_delete(gtest);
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
