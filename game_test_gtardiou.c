#define __USE_GNU
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// include "game.h"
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

// ********** TEST DUMMY **********

bool test_dummy() { return 1; }

// ********** TEST GET NUMBER **********

bool test_game_get_number()
{
  // Creates a basic empty game (not using any extended function)
  game gtest = game_new_empty();
  ASSERT(gtest);

  // Checks if we get the correct value (number) of the square
  square play = S_ZERO;
  uint i = 0, j = 0;
  game_set_square(gtest, i, j, play);
  bool answr1 = (game_get_number(gtest, i, j) == 0);

  if (answr1 == false) {
    game_delete(gtest);
    return false;
  }
  game_delete(gtest);

  return true;
}

// ********** TEST GET NEXT SQUARE **********

bool test_game_get_next_square()
{
  // Creates a specific array, and a basic game (wrapping=FALSE)
  square array[16] = { S_ZERO,  S_ONE,   S_ZERO, S_ZERO,  S_EMPTY, S_ONE, S_ZERO, S_EMPTY,
                       S_EMPTY, S_EMPTY, S_ZERO, S_EMPTY, S_ONE,   S_ONE, S_ONE,  S_EMPTY };
  game gtestbasic = game_new_ext(4, 4, array, false, false);
  ASSERT(gtestbasic);

  // Checks on valid parameters inside the grid (all answers should be TRUE)
  bool answr1 = (game_get_next_number(gtestbasic, 1, 1, RIGHT, 1) == game_get_number(gtestbasic, 1, 2));
  bool answr2 = (game_get_next_number(gtestbasic, 1, 1, LEFT, 1) == game_get_number(gtestbasic, 1, 0));
  bool answr3 = (game_get_next_number(gtestbasic, 1, 1, UP, 1) == game_get_number(gtestbasic, 0, 1));
  bool answr4 = (game_get_next_number(gtestbasic, 1, 1, DOWN, 1) == game_get_number(gtestbasic, 2, 1));

  // Checks out of the grid (all answers should be TRUE)
  bool answr5 = (game_get_next_number(gtestbasic, 1, 0, LEFT, 1) == -1);
  bool answr6 = (game_get_next_number(gtestbasic, 1, 0, UP, 2) == -1);
  bool answr7 = (game_get_next_number(gtestbasic, 3, 3, RIGHT, 1) == -1);
  bool answr8 = (game_get_next_number(gtestbasic, 3, 3, DOWN, 1) == -1);

  if (!answr1 || !answr2 || !answr3 || !answr4 || !answr5 || !answr6 || !answr7 || !answr8) {
    game_delete(gtestbasic);
    return false;
  }
  game_delete(gtestbasic);

  // wrapping
  game gwrapped = game_new_ext(4, 4, array, true, false);

  answr1 = (game_get_next_square(gwrapped, 1, 1, RIGHT, 1) == game_get_square(gwrapped, 1, 2));
  answr2 = (game_get_next_square(gwrapped, 1, 1, LEFT, 1) == game_get_square(gwrapped, 1, 0));
  answr3 = (game_get_next_square(gwrapped, 1, 1, UP, 1) == game_get_square(gwrapped, 0, 1));
  answr4 = (game_get_next_square(gwrapped, 1, 1, DOWN, 1) == game_get_square(gwrapped, 2, 1));

  // Checks out of the grid with wrapping=TRUE (all answers should be TRUE)
  answr5 = (game_get_next_square(gwrapped, 1, 0, LEFT, 1) == game_get_square(gwrapped, 1, 3));
  answr6 = (game_get_next_square(gwrapped, 1, 0, UP, 2) == game_get_square(gwrapped, 3, 0));
  answr7 = (game_get_next_square(gwrapped, 2, 3, RIGHT, 1) == game_get_square(gwrapped, 2, 0));
  answr8 = (game_get_next_square(gwrapped, 2, 3, DOWN, 2) == game_get_square(gwrapped, 0, 3));
  if (!answr1 || !answr2 || !answr3 || !answr4 || !answr5 || !answr6 || !answr7 || !answr8) {
    game_delete(gwrapped);
    return false;
  }
  game_delete(gwrapped);
  return true;
}

// ********** TEST GET NEXT NUMBER **********

bool test_game_get_next_number()
{
  // Creates a specific array, and a basic game (wrapping=FALSE)
  square array[16] = { S_ZERO,  S_ONE,   S_ZERO, S_ZERO,  S_EMPTY, S_ONE, S_ZERO, S_EMPTY,
                       S_EMPTY, S_EMPTY, S_ZERO, S_EMPTY, S_ONE,   S_ONE, S_ONE,  S_EMPTY };
  game gtestbasic = game_new_ext(4, 4, array, false, false);
  ASSERT(gtestbasic);

  // Checks on valid parameters inside the grid (all answers should be TRUE)
  bool answr1 = (game_get_next_number(gtestbasic, 1, 1, RIGHT, 1) == game_get_number(gtestbasic, 1, 2));
  bool answr2 = (game_get_next_number(gtestbasic, 1, 1, LEFT, 1) == game_get_number(gtestbasic, 1, 0));
  bool answr3 = (game_get_next_number(gtestbasic, 1, 1, UP, 1) == game_get_number(gtestbasic, 0, 1));
  bool answr4 = (game_get_next_number(gtestbasic, 1, 1, DOWN, 1) == game_get_number(gtestbasic, 2, 1));

  // Checks out of the grid (all answers should be TRUE)
  bool answr5 = (game_get_next_number(gtestbasic, 1, 0, LEFT, 1) == -1);
  bool answr6 = (game_get_next_number(gtestbasic, 1, 0, UP, 2) == -1);
  bool answr7 = (game_get_next_number(gtestbasic, 3, 3, RIGHT, 1) == -1);
  bool answr8 = (game_get_next_number(gtestbasic, 3, 3, DOWN, 1) == -1);

  if (!answr1 || !answr2 || !answr3 || !answr4 || !answr5 || !answr6 || !answr7 || !answr8) {
    game_delete(gtestbasic);
    return false;
  }
  game_delete(gtestbasic);

  // Using the same array, creates an other game with wrapping=TRUE
  game gtestext = game_new_ext(4, 4, array, true, false);
  ASSERT(gtestext);

  // Checks with valid parameters inside the grid (all answers should be TRUE)
  answr1 = (game_get_next_number(gtestext, 1, 1, RIGHT, 1) == game_get_number(gtestext, 1, 2));
  answr2 = (game_get_next_number(gtestext, 1, 1, LEFT, 1) == game_get_number(gtestext, 1, 0));
  answr3 = (game_get_next_number(gtestext, 1, 1, UP, 1) == game_get_number(gtestext, 0, 1));
  answr4 = (game_get_next_number(gtestext, 1, 1, DOWN, 1) == game_get_number(gtestext, 2, 1));

  // Checks out of the grid with wrapping=TRUE (all answers should be TRUE)
  answr5 = (game_get_next_number(gtestext, 1, 0, LEFT, 1) == game_get_number(gtestext, 1, 3));
  answr6 = (game_get_next_number(gtestext, 1, 0, UP, 2) == game_get_number(gtestext, 3, 0));
  answr7 = (game_get_next_number(gtestext, 3, 3, RIGHT, 1) == game_get_number(gtestext, 3, 0));
  answr8 = (game_get_next_number(gtestext, 3, 3, DOWN, 1) == game_get_number(gtestext, 0, 3));

  if (!answr1 || !answr2 || !answr3 || !answr4 || !answr5 || !answr6 || !answr7 || !answr8) {
    game_delete(gtestext);
    return false;
  }
  game_delete(gtestext);

  return true;
}

// ********** TEST IS EMPTY **********

bool test_game_is_empty()
{
  // Creates a basic empty game
  game gtestext = game_new_empty_ext(6, 4, false, false);
  ASSERT(gtestext);

  // Checks emptiness with an EMPTY square (answer should be TRUE)
  uint j = 0, i = 0;
  bool answr1 = game_is_empty(gtestext, i, j);

  // Checks emptiness with an ZERO square (answer should be FALSE)
  square play = S_ZERO;
  game_set_square(gtestext, i, j, play);
  bool answr2 = game_is_empty(gtestext, i, j);

  if (answr1 == false || answr2 == true) {
    game_delete(gtestext);
    return false;
  }

  game_delete(gtestext);
  return true;
}

// ********** TEST IS IMMUTABLE **********

bool test_game_is_immutable()
{
  // Creates a game with wrapping=TRUE
  game gtestext = game_new_empty_ext(6, 4, false, false);
  ASSERT(gtestext);

  // Checks immutability with all true IMMUTABLE squares (answer should be TRUE)
  uint i = 0, j = 2;
  square play = S_IMMUTABLE_ONE;
  game_set_square(gtestext, i, j, play);
  bool answr = game_is_immutable(gtestext, i, j);

  j = 3;
  square play2 = S_IMMUTABLE_ZERO;
  game_set_square(gtestext, i, j, play2);

  bool answr2 = game_is_immutable(gtestext, i, j);

  // Checks immutability with an EMPTY square (answer should be FALSE)
  j = 0;
  bool answr3 = game_is_immutable(gtestext, i, j);

  game_set_square(gtestext, 1, 1, S_ZERO);
  bool answr4 = game_is_immutable(gtestext, 1, 1);

  game_set_square(gtestext, 2, 2, S_ONE);
  bool answr5 = game_is_immutable(gtestext, 2, 2);

  if (!answr || !answr2 || answr3 || answr4 || answr5) {
    game_delete(gtestext);
    return false;
  }

  game_delete(gtestext);
  return true;
}

// ********** TEST HAS ERROR **********

bool test_game_has_error()
{
  // Creates specific arrays and games for the purpose of the test.
  // Those arrays are built so that all error cases are tested
  square arrayCommon[36] = { S_EMPTY, S_ONE,   S_EMPTY, S_ZERO,  S_EMPTY, S_EMPTY, S_ONE,   S_ONE,   S_ONE,
                             S_ZERO,  S_EMPTY, S_ONE,   S_EMPTY, S_ONE,   S_EMPTY, S_EMPTY, S_EMPTY, S_EMPTY,
                             S_EMPTY, S_EMPTY, S_EMPTY, S_EMPTY, S_EMPTY, S_EMPTY, S_EMPTY, S_EMPTY, S_EMPTY,
                             S_EMPTY, S_EMPTY, S_EMPTY, S_EMPTY, S_ONE,   S_EMPTY, S_ZERO,  S_EMPTY, S_EMPTY };

  square arrayUnique[36] = { S_ONE,   S_ONE,   S_EMPTY, S_EMPTY, S_EMPTY, S_EMPTY, S_ONE,  S_ONE, S_EMPTY,
                             S_EMPTY, S_EMPTY, S_EMPTY, S_ZERO,  S_ZERO,  S_ONE,   S_ZERO, S_ONE, S_ONE,
                             S_ZERO,  S_ZERO,  S_EMPTY, S_EMPTY, S_EMPTY, S_EMPTY, S_ONE,  S_ONE, S_EMPTY,
                             S_EMPTY, S_EMPTY, S_EMPTY, S_ZERO,  S_ZERO,  S_ONE,   S_ZERO, S_ONE, S_ONE };

  cgame testBasic = game_new_ext(6, 6, arrayCommon, false, false);
  cgame testUnique = game_new_ext(6, 6, arrayUnique, false, true);
  cgame testWrap = game_new_ext(6, 6, arrayCommon, true, false);
  ASSERT(testBasic);
  ASSERT(testUnique);
  ASSERT(testWrap);

  // These values were determined by a hand computed pass, verified by multiple test pass through our function
  int basicResult = 7;
  int uniqueResult = 20;
  int wrapResult = 10;
  int basicCount = 0;
  int uniqueCount = 0;
  int wrapCount = 0;

  // We range the game and each time an error is spotted, we add one to the count of the associated game
  // At the end, xxxResult and xxxCount should be equal to pass the test
  for (int i = 0; i < game_nb_cols(testBasic); i++) {
    for (int j = 0; j < game_nb_rows(testBasic); j++) {
      basicCount += (int)(game_has_error(testBasic, i, j) != 0);
      uniqueCount += (int)(game_has_error(testUnique, i, j) != 0);
      wrapCount += (int)(game_has_error(testWrap, i, j) != 0);
    }
  }
  // We left this comment because it helps visualizing what we meant by the error counter,
  // feel free to uncomment it while testing this function
  // printf("basic : %d | unique : %d | wrap : %d\n", basicCount, uniqueCount, wrapCount);

  game_delete((game)testBasic);
  game_delete((game)testUnique);
  game_delete((game)testWrap);

  bool b = (basicCount == basicResult && uniqueCount == uniqueResult && wrapCount == wrapResult);

  return b;
}

// ********** TEST CHECK MOVE **********

bool test_game_check_move()
{
  // Creates a basic EMPTY game, and one with wrapping set to TRUE
  game gtestext1 = game_new_empty_ext(4, 4, false, false);
  ASSERT(gtestext1);
  game gtestext2 = game_new_empty_ext(4, 4, true, false);
  ASSERT(gtestext2);

  // Tries playing a move in and out of the grid
  uint i = 9, j = 9;
  square play = S_ONE;
  bool answr1 = (game_check_move(gtestext1, 0, 0, play) == true);
  bool answr2 = (game_check_move(gtestext1, i, j, play) == false);
  bool answr3 = (game_check_move(gtestext2, i, j, play) == true);

  // Tries playing a move on an IMMUTABLE square
  i = 0, j = 1;
  square playimmut = S_IMMUTABLE_ONE;
  game_set_square(gtestext1, i, j, playimmut);  // sets an immutable square in the two created games
  game_set_square(gtestext2, i, j, playimmut);
  bool answr4 = (game_check_move(gtestext1, i, j, play) == false);
  bool answr5 = (game_check_move(gtestext2, i, j, play) == false);
  bool answr6 = (game_check_move(gtestext2, i, 5, play) == false);  // checks the wrapping

  // Tries playing an IMMUTABLE move
  i = 3;
  bool answr7 = (game_check_move(gtestext1, i, j, playimmut) == false);
  bool answr8 = (game_check_move(gtestext2, i, j, playimmut) == false);
  bool answr9 = (game_check_move(gtestext2, i, 5, playimmut) == false);  // checks the wrapping

  if (answr1 == false) {
    game_delete(gtestext1);
    game_delete(gtestext2);
    return false;
  }
  if (answr2 == false) {
    game_delete(gtestext1);
    game_delete(gtestext2);
    return false;
  }
  if (answr3 == false) {
    game_delete(gtestext1);
    game_delete(gtestext2);
    return false;
  }
  if (answr4 == false) {
    game_delete(gtestext1);
    game_delete(gtestext2);
    return false;
  }
  if (answr5 == false) {
    game_delete(gtestext1);
    game_delete(gtestext2);
    return false;
  }
  if (answr6 == false) {
    game_delete(gtestext1);
    game_delete(gtestext2);
    return false;
  }
  if (answr7 == false) {
    game_delete(gtestext1);
    game_delete(gtestext2);
    return false;
  }
  if (answr8 == false) {
    game_delete(gtestext1);
    game_delete(gtestext2);
    return false;
  }
  if (answr9 == false) {
    game_delete(gtestext1);
    game_delete(gtestext2);
    return false;
  }

  game_delete(gtestext1);
  game_delete(gtestext2);
  return true;
}

// ********** USAGE **********

void usage(int argc, char* argv[])
{
  fprintf(stderr, "Usage: %s <testname> [<...>]\n", argv[0]);
  exit(EXIT_FAILURE);
}

// ********** MAIN ROUTINE **********

int main(int argc, char* argv[])
{
  if (argc != 2) usage(argc, argv);

  // Start test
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

  if (ok) {
    fprintf(stderr, "Test \"%s\" finished: SUCCESS\n", argv[1]);
    return EXIT_SUCCESS;
  }
  else {
    fprintf(stderr, "Test \"%s\" finished: FAILURE\n", argv[1]);
    return EXIT_FAILURE;
  }
}
