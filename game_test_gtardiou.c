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
  game gtest = game_new_empty();
  ASSERT(gtest);
  // game gtestext1 = game_new_empty_ext(6, 4, true, false);
  // ASSERT(gtestext1);

  square play = S_ZERO;
  uint i = 0, j = 0;
  game_set_square(gtest, i, j, play);
  // game_set_square(gtestext1, 0, 2, play);
  bool answr1 = (game_get_number(gtest, i, j) == 0);
  // bool answr2 = (game_get_number(gtestext1, 6, 2) == 0);

  // bool answr3;
  // game_set_square(gtest1, 2, 2, S_ZERO);
  // game_set_square(gtest1, 3, 2, S_ONE);
  // if (game_get_number(gtest1, 2, 2) != 0 || game_get_number(gtest1, 3, 2) != 1 || game_get_number(gtest1, 1, 2) != -1) {
  //   answr3 = false;
  // }
  // || answr3

  if (answr1 == false) {
    game_delete(gtest);
    // game_delete(gtestext1);
    return false;
  }

  // if ((answr2 == false)) {
  //   game_delete(gtest);
  //   game_delete(gtestext1);
  //   return false;
  // }

  game_delete(gtest);
  // game_delete(gtestext1);
  return true;

  // game gtest1 = game_new_empty();
  // ASSERT(gtest1);
  // game gtest2 = game_new_empty_ext(2, 4, true, true);
  // ASSERT(gtest2);

  // square play = S_ZERO;
  // uint i = 0, j = 0;
  // game_set_square(gtest1, i, j, play);
  // game_set_square(gtest2, 0, 2, play);
  // bool answr1 = (game_get_number(gtest1, i, j) == 0);
  // bool answr2 = (game_get_number(gtest2, 2, 2) == 0);  // test if changecoords okay

  // bool answr3;
  // game_set_square(gtest1, 2, 2, S_ZERO);
  // game_set_square(gtest1, 3, 2, S_ONE);
  // if (game_get_number(gtest1, 2, 2) != 0 || game_get_number(gtest1, 3, 2) != 1 || game_get_number(gtest1, 1, 2) != -1) {
  //   answr3 = false;
  // }

  // game_delete(gtest1);
  // game_delete(gtest2);
  // if ((answr1 || answr2 || answr3) == false) {
  //   return false;
  // }
  // return true;
}

// ********** TEST GET NEXT SQUARE **********

bool test_game_get_next_square()
{
  square array[16] = { S_ZERO,  S_ONE,   S_ZERO, S_ZERO,  S_EMPTY, S_ONE, S_ZERO, S_EMPTY,
                       S_EMPTY, S_EMPTY, S_ZERO, S_EMPTY, S_ONE,   S_ONE, S_ONE,  S_EMPTY };
  game gtestbasic = game_new_ext(4, 4, array, false, false);
  ASSERT(gtestbasic);

  // check on valid parameters with wrap=FALSE
  bool answr1 = (game_get_next_square(gtestbasic, 1, 1, RIGHT, 1) == game_get_square(gtestbasic, 1, 2));
  bool answr2 = (game_get_next_square(gtestbasic, 1, 1, LEFT, 1) == game_get_square(gtestbasic, 1, 0));
  bool answr3 = (game_get_next_square(gtestbasic, 1, 1, UP, 1) == game_get_square(gtestbasic, 0, 1));
  bool answr4 = (game_get_next_square(gtestbasic, 1, 1, DOWN, 1) == game_get_square(gtestbasic, 2, 1));

  // check out of the grid with wrap=FALSE
  bool answr5 = (game_get_next_square(gtestbasic, 1, 0, LEFT, 1) == -1);
  bool answr6 = (game_get_next_square(gtestbasic, 1, 0, UP, 2) == -1);
  bool answr7 = (game_get_next_square(gtestbasic, 3, 3, RIGHT, 1) == -1);
  bool answr8 = (game_get_next_square(gtestbasic, 3, 3, DOWN, 1) == -1);

  if ((answr1 || answr2 || answr3 || answr4 || answr5 || answr6 || answr7 || answr8) == false) {
    game_delete(gtestbasic);
    return false;
  }
  game_delete(gtestbasic);

  game gtestext = game_new_ext(4, 4, array, true, false);
  ASSERT(gtestext);

  // check on valid parameters with wrap=TRUE
  answr1 = (game_get_next_square(gtestext, 1, 1, RIGHT, 1) == game_get_square(gtestext, 1, 2));
  // printf("ANSWR1  Expected: 1 : %d, Received: %d\n", game_get_square(gtestext, 1, 2), game_get_next_square(gtestext, 1, 1,
  // RIGHT, 1));
  answr2 = (game_get_next_square(gtestext, 1, 1, LEFT, 1) == game_get_square(gtestext, 1, 0));
  // printf("ANSWR2  Expected: -0 : %d, Received: %d\n", game_get_square(gtestext, 1, 0), game_get_next_square(gtestext, 1, 1,
  // LEFT, 1));
  answr3 = (game_get_next_square(gtestext, 1, 1, UP, 1) == game_get_square(gtestext, 0, 1));
  // printf("ANSWR3  Expected: 2 : %d, Received: %d\n", game_get_square(gtestext, 0, 1), game_get_next_square(gtestext, 1, 1,
  // UP, 1));
  answr4 = (game_get_next_square(gtestext, 1, 1, DOWN, 1) == game_get_square(gtestext, 2, 1));
  // printf("ANSWR4  Expected: 0 : %d, Received: %d\n", game_get_square(gtestext, 2, 1), game_get_next_square(gtestext, 1, 1,
  // DOWN, 1));

  // check wrapping basic
  answr5 = (game_get_next_square(gtestext, 1, 0, LEFT, 1) == game_get_square(gtestext, 1, 3));
  // printf("ANSWR5  Expected: 0 : %d, Received: %d\n", game_get_square(gtestext, 1, 3), game_get_next_square(gtestext, 1, 0,
  // LEFT, 1));
  answr6 = (game_get_next_square(gtestext, 1, 0, UP, 2) == game_get_square(gtestext, 3, 0));
  printf("\n\n\n");
  // printf("ANSWR6  Expected: 2 : %d, Received: %d\n", game_get_square(gtestext, 3, 0), game_get_next_square(gtestext, 1, 0,
  // UP, 2));
  answr7 = (game_get_next_square(gtestext, 2, 3, RIGHT, 1) == game_get_square(gtestext, 2, 0));
  printf("ANSWR7  Expected: 0 : %d, Received: %d\n\n\n", game_get_square(gtestext, 2, 0),
         game_get_next_square(gtestext, 2, 3, RIGHT, 1));
  answr8 = (game_get_next_square(gtestext, 2, 3, DOWN, 2) == game_get_square(gtestext, 0, 3));
  // printf("ANSWR8  Expected: 1 : %d, Received: %d\n", game_get_square(gtestext, 0, 3), game_get_next_square(gtestext, 3, 3,
  // DOWN, 1));

  // check wrapping corners
  bool answr9 = (game_get_next_square(gtestext, 0, 3, RIGHT, 1) == game_get_square(gtestext, 3, 0));
  // printf("ANSWR9  Expected: 2 : %d, Received: %d\n", game_get_square(gtestext, 3, 0), game_get_next_square(gtestext, 0, 3,
  // RIGHT, 1));
  bool answr10 = (game_get_next_square(gtestext, 3, 3, RIGHT, 1) == game_get_square(gtestext, 0, 0));
  // printf("ANSWR10  Expected: 1 : %d, Received: %d\n", game_get_square(gtestext, 0, 0), game_get_next_square(gtestext, 3, 3,
  // RIGHT, 1));
  bool answr11 = (game_get_next_square(gtestext, 0, 0, LEFT, 1) == game_get_square(gtestext, 3, 3));
  // printf("ANSWR11  Expected: 0 : %d, Received: %d\n", game_get_square(gtestext, 3, 3), game_get_next_square(gtestext, 0, 0,
  // LEFT, 1));
  printf("\n\n\n");
  bool answr12 = (game_get_next_square(gtestext, 3, 0, LEFT, 1) == game_get_square(gtestext, 0, 3));
  // printf("ANSWR12  Expected: 1 : %d, Received: %d\n", game_get_square(gtestext, 0, 3), game_get_next_square(gtestext, 3, 0,
  // LEFT, 1));

  if ((answr1 || answr2 || answr3 || answr4 || answr5 || answr6 || answr7 || answr8 || answr9 || answr10 || answr11 ||
       answr12) == false) {
    game_delete(gtestext);
    return false;
  }
  game_delete(gtestext);

  return true;
}

/*
  game gtestext1 = game_new_empty_ext(6, 4, false, false);
  ASSERT(gtestext1);
  game gtestext2 = game_new_empty_ext(6, 4, true, false);
  ASSERT(gtestext2);
  square playzero = S_ZERO;
  square playone = S_ONE;

  // Check a valid and basic next number (wrap' = false)
  uint i = 1, j = 1;
  direction dir = RIGHT;
  int dist = 1;
  game_set_square(gtestext1, i, j, playzero);
  game_set_square(gtestext1, i, j + dist, playone);
  bool answr1 = (game_get_next_square(gtestext1, i, j, dir, dist) == game_get_square(gtestext1, i, j + dist));
  // Check an out of grid next number (wrap' = false and wrap' = true)
  j = 3;
  bool answr2 = (game_get_next_square(gtestext1, i, j, dir, dist) == -1);
  // bool answr3 = (game_get_next_square(gtestext2, i, j, dir, dist) == game_get_square(gtestext2, i, j + dist));

  // Check an out of grid next number (wrap' = false and wrap' = true)
  dist = 2;
  i = 0;
  j = 0;
  dir = UP;
  bool answr4 = (game_get_next_square(gtestext1, i, j, dir, dist) == -1);
  // bool answr5 = (game_get_next_square(gtestext2, i, j, dir, dist) == game_get_square(gtestext2, i - dist, j));

  dir = LEFT;
  bool answr6 = (game_get_next_square(gtestext1, i, j, dir, dist) == -1);
  // bool answr7 = (game_get_next_square(gtestext2, i, j, dir, dist) == game_get_square(gtestext2, i, j - dist));

  i = 5;
  dir = DOWN;
  bool answr8 = (game_get_next_square(gtestext1, i, j, dir, dist) == -1);
  // bool answr9 = (game_get_next_square(gtestext2, i, j, dir, dist) == game_get_square(gtestext2, i + dist, j));
/////////
    // Check if we can go to the other corner (wrap' = true)

    j = 3;
    dir = RIGHT;
    dist = 1;
    bool answr10 = (game_get_next_square(gtestext2, i, j, dir, dist) == game_get_square(gtestext2, 0, 0));

    i = 0;
    j = 0;
    dir = LEFT;
    dist = 1;
    bool answr11 = (game_get_next_square(gtestext2, i, j, dir, dist) == game_get_square(gtestext2, 5, 3));

    j = 3;
    dir = RIGHT;
    dist = 1;
    bool answr12 = (game_get_next_square(gtestext2, i, j, dir, dist) == game_get_square(gtestext2, 5, 0));

    i = 5;
    j = 0;
    dir = LEFT;
    dist = 1;
    bool answr13 = (game_get_next_square(gtestext2, i, j, dir, dist) == game_get_square(gtestext2, 0, 3));
  ///////////////
  //|| answr3 || answr5 || answr7  || answr9 || answr10 || answr11 || answr12 || answr13

  if ((answr1 || answr2 || answr4 || answr6 || answr8) == false) {
    game_delete(gtestext1);
    // game_delete(gtestext2);
    return false;
  }

  game_delete(gtestext1);
  // game_delete(gtestext2);
  return true;
}

*/

// ********** TEST GET NEXT NUMBER **********

bool test_game_get_next_number()
{
  square array[16] = { S_ZERO,  S_ONE,   S_ZERO, S_ZERO,  S_EMPTY, S_ONE, S_ZERO, S_EMPTY,
                       S_EMPTY, S_EMPTY, S_ZERO, S_EMPTY, S_ONE,   S_ONE, S_ONE,  S_EMPTY };
  game gtestbasic = game_new_ext(4, 4, array, false, false);
  ASSERT(gtestbasic);

  // check on valid parameters with wrap=FALSE
  bool answr1 = (game_get_next_number(gtestbasic, 1, 1, RIGHT, 1) == game_get_number(gtestbasic, 1, 2));
  bool answr2 = (game_get_next_number(gtestbasic, 1, 1, LEFT, 1) == game_get_number(gtestbasic, 1, 0));
  bool answr3 = (game_get_next_number(gtestbasic, 1, 1, UP, 1) == game_get_number(gtestbasic, 0, 1));
  bool answr4 = (game_get_next_number(gtestbasic, 1, 1, DOWN, 1) == game_get_number(gtestbasic, 2, 1));

  // check out of the grid with wrap=FALSE
  bool answr5 = (game_get_next_number(gtestbasic, 1, 0, LEFT, 1) == -1);
  bool answr6 = (game_get_next_number(gtestbasic, 1, 0, UP, 2) == -1);
  bool answr7 = (game_get_next_number(gtestbasic, 3, 3, RIGHT, 1) == -1);
  bool answr8 = (game_get_next_number(gtestbasic, 3, 3, DOWN, 1) == -1);

  if ((answr1 || answr2 || answr3 || answr4 || answr5 || answr6 || answr7 || answr8) == false) {
    game_delete(gtestbasic);
    return false;
  }
  game_delete(gtestbasic);

  game gtestext = game_new_ext(4, 4, array, true, false);
  ASSERT(gtestext);

  // check on valid parameters with wrap=TRUE
  answr1 = (game_get_next_number(gtestext, 1, 1, RIGHT, 1) == game_get_number(gtestext, 1, 2));
  answr2 = (game_get_next_number(gtestext, 1, 1, LEFT, 1) == game_get_number(gtestext, 1, 0));
  answr3 = (game_get_next_number(gtestext, 1, 1, UP, 1) == game_get_number(gtestext, 0, 1));
  answr4 = (game_get_next_number(gtestext, 1, 1, DOWN, 1) == game_get_number(gtestext, 2, 1));

  // check wrapping basic
  answr5 = (game_get_next_number(gtestext, 1, 0, LEFT, 1) == game_get_number(gtestext, 1, 3));
  answr6 = (game_get_next_number(gtestext, 1, 0, UP, 2) == game_get_number(gtestext, 3, 0));
  answr7 = (game_get_next_number(gtestext, 3, 3, RIGHT, 1) == game_get_number(gtestext, 3, 0));
  answr8 = (game_get_next_number(gtestext, 3, 3, DOWN, 1) == game_get_number(gtestext, 0, 3));

  // check wrapping corners
  bool answr9 = (game_get_next_number(gtestext, 0, 3, RIGHT, 1) == game_get_number(gtestext, 3, 0));
  bool answr10 = (game_get_next_number(gtestext, 3, 3, RIGHT, 1) == game_get_number(gtestext, 0, 0));
  bool answr11 = (game_get_next_number(gtestext, 0, 0, LEFT, 1) == game_get_number(gtestext, 3, 3));
  bool answr12 = (game_get_next_number(gtestext, 3, 0, RIGHT, 1) == game_get_number(gtestext, 0, 3));

  if ((answr1 || answr2 || answr3 || answr4 || answr5 || answr6 || answr7 || answr8 || answr9 || answr10 || answr11 ||
       answr12) == false) {
    game_delete(gtestext);
    return false;
  }
  game_delete(gtestext);

  return true;
}

/*
{
  game gtestext1 = game_new_empty_ext(6, 4, false, false);
  ASSERT(gtestext1);
  // game gtestext2 = game_new_empty_ext(6, 4, true, false);
  // ASSERT(gtestext2);
  square playzero = S_ZERO;
  square playone = S_ONE;

  // Check a valid and basic next number (wrap' = false)
  uint i = 1, j = 1;
  direction dir = RIGHT;
  int dist = 1;
  game_set_square(gtestext1, i, j, playzero);
  game_set_square(gtestext1, i, j + dist, playone);
  bool answr1 = (game_get_next_number(gtestext1, i, j, dir, dist) == game_get_number(gtestext1, i, j + dist));

  // Check an out of grid next number (wrap' = false and wrap' = true)
  j = 3;
  bool answr2 = (game_get_next_number(gtestext1, i, j, dir, dist) == -1);
  // bool answr3 = (game_get_next_number(gtestext2, i, j, dir, dist) == game_get_number(gtestext2, i, j + dist));

  dist = 2;
  i = 0;
  j = 0;
  dir = UP;
  bool answr4 = (game_get_next_number(gtestext1, i, j, dir, dist) == game_get_number(gtestext1, i, j + dist));
  // bool answr5 = (game_get_next_number(gtestext2, i, j, dir, dist) == game_get_number(gtestext2, i - dist, j));

  dir = LEFT;
  bool answr6 = (game_get_next_number(gtestext1, i, j, dir, dist) == -1);
  // bool answr7 = (game_get_next_number(gtestext2, i, j, dir, dist) == game_get_number(gtestext2, i, j - dist));

  i = 5;
  dir = DOWN;
  bool answr8 = (game_get_next_number(gtestext1, i, j, dir, dist) == -1);
  // bool answr9 = (game_get_next_number(gtestext2, i, j, dir, dist) == game_get_number(gtestext2, i + dist, j));

    // Check if we can go to the other corner (wrap' = true)
    j = 3;
    dir = RIGHT;
    dist = 1;
    bool answr10 = (game_get_next_number(gtestext2, i, j, dir, dist) == game_get_number(gtestext2, 0, 0));

    i = 0;
    j = 0;
    dir = LEFT;
    dist = 1;
    bool answr11 = (game_get_next_number(gtestext2, i, j, dir, dist) == game_get_number(gtestext2, 5, 3));

    j = 3;
    dir = RIGHT;
    dist = 1;
    bool answr12 = (game_get_next_number(gtestext2, i, j, dir, dist) == game_get_number(gtestext2, 5, 0));

    i = 5;
    j = 0;
    dir = LEFT;
    dist = 1;
    bool answr13 = (game_get_next_number(gtestext2, i, j, dir, dist) == game_get_number(gtestext2, 0, 3));

   answr3 || answr5 || answr7 || answr9 || answr10 || answr11 || answr12 || answr13

  if ((answr1 || answr2 || answr4 || answr6 || answr8) == false) {
    game_delete(gtestext1);
    // game_delete(gtestext2);
    return false;
  }

  game_delete(gtestext1);
  // game_delete(gtestext2);
  return true;
}
*/

// ********** TEST IS EMPTY **********

bool test_game_is_empty()
{
  game gtestext1 = game_new_empty_ext(6, 4, false, false);
  ASSERT(gtestext1);

  uint j = 0, i = 0;
  square play = S_EMPTY;
  game_set_square(gtestext1, i, j, play);
  bool answr1 = game_is_empty(gtestext1, i, j);

  play = S_ZERO;
  game_set_square(gtestext1, i, j, play);
  bool answr2 = game_is_empty(gtestext1, i, j);

  if (answr1 == false || answr2 == true) {
    game_delete(gtestext1);
    return false;
  }

  game_delete(gtestext1);
  return true;
}

// ********** TEST IS IMMUTABLE **********

bool test_game_is_immutable()
{
  game gtestext1 = game_new_empty_ext(6, 4, true, false);
  ASSERT(gtestext1);

  // Check with Immutable_One, Empty and Immutable_Zero

  uint i = 0, j = 2;
  square play = S_IMMUTABLE_ONE;
  game_set_square(gtestext1, i, j, play);
  bool answr = game_is_immutable(gtestext1, i, j);

  j = 0;
  bool answr2 = game_is_immutable(gtestext1, i, j);

  j = 3;
  square play2 = S_IMMUTABLE_ZERO;
  game_set_square(gtestext1, i, j, play2);

  bool answr3 = game_is_immutable(gtestext1, i, j);

  // Check with wrapping: in a row, then in a column
  /*
  j = 6;
  bool answr4 = game_is_immutable(gtestext1, i, j);

    i = 6;
    j = 2;
    bool answr5 = game_is_immutable(gtestext1, i, j);

    if ((answr || answr3 || answr4 || answr5) == false || answr2 == true) {
      game_delete(gtestext1);
      return EXIT_FAILURE;
    } */

  if ((answr || answr3) == false || answr2 == true) {
    game_delete(gtestext1);
    return EXIT_FAILURE;
  }

  game_delete(gtestext1);
  return true;
}

// ********** TEST HAS ERROR **********

bool test_game_has_error()
{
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

  int basicResult =
      7;  // these values were determined by a hand computed pass, verified by multiple test pass through our function
  int uniqueResult = 20;
  int wrapResult = 10;
  int basicCount = 0;
  int uniqueCount = 0;
  int wrapCount = 0;

  for (int i = 0; i < game_nb_cols(testBasic); i++) {
    for (int j = 0; j < game_nb_rows(testBasic); j++) {
      basicCount += (int)(game_has_error(testBasic, i, j) != 0);
      uniqueCount += (int)(game_has_error(testUnique, i, j) != 0);
      wrapCount += (int)(game_has_error(testWrap, i, j) != 0);
    }
  }
  printf("basic : %d | unique : %d | wrap : %d\n", basicCount, uniqueCount, wrapCount);

  game_delete((game)testBasic);
  game_delete((game)testUnique);
  game_delete((game)testWrap);

  bool b = (basicCount == basicResult && uniqueCount == uniqueResult && wrapCount == wrapResult);

  return b;
}
/*square array1[24] = { S_EMPTY, S_EMPTY, S_EMPTY, S_ONE,   S_EMPTY, S_ONE,   S_ONE,   S_ONE,
                      S_EMPTY, S_EMPTY, S_EMPTY, S_EMPTY, S_EMPTY, S_EMPTY, S_EMPTY, S_EMPTY,
                      S_EMPTY, S_EMPTY, S_EMPTY, S_EMPTY, S_EMPTY, S_EMPTY, S_EMPTY, S_EMPTY };
game gtestext1 = game_new_ext(6, 4, array1, false, false);
ASSERT(gtestext1);

bool answr1 = (game_has_error(gtestext1, 0, 0) != ERROR_CODE);
bool answr2 = (game_has_error(gtestext1, 1, 1) == ERROR_CODE);
bool answr3 = (game_has_error(gtestext1, 1, 3) == ERROR_CODE);

// printf("%d %d %d\n", answr1, answr2, answr3);
if ((answr1 || answr2 || answr3) == false) {
  game_delete(gtestext1);
  return false;
}

game_delete(gtestext1);

square array2[24] = { S_EMPTY, S_EMPTY, S_ZERO,  S_EMPTY, S_ZERO, S_EMPTY, S_ZERO, S_ZERO, S_EMPTY, S_EMPTY, S_EMPTY, S_EMPTY,
                      S_EMPTY, S_EMPTY, S_EMPTY, S_EMPTY, S_ZERO, S_ONE,   S_ZERO, S_ONE,  S_ZERO,  S_ONE,   S_ZERO,  S_ONE };

game gtestext2 = game_new_ext(6, 4, array2, false, true);
ASSERT(gtestext2);
if (game_is_unique(gtestext2)) {
  bool answr4 = (game_has_error(gtestext2, 1, 2) != ERROR_CODE);
  bool answr5 = (game_has_error(gtestext2, 4, 2) == ERROR_CODE);
  bool answr6 = (game_has_error(gtestext2, 4, 0) == ERROR_CODE);
  if ((answr4 || answr5 || answr6) == false) {
    game_delete(gtestext2);
    return false;
  }
}*/

/*
  square array2[24] = { S_EMPTY, S_EMPTY, S_ZERO,  S_EMPTY, S_ZERO, S_EMPTY, S_ZERO, S_ZERO, S_EMPTY, S_EMPTY, S_EMPTY,
  S_EMPTY, S_EMPTY, S_EMPTY, S_EMPTY, S_EMPTY, S_ZERO, S_ONE,   S_ZERO, S_ONE,  S_ZERO,  S_ONE,   S_ZERO,  S_ONE }; game
  gtestext2 = game_new_ext(6, 4, array2, true, true); ASSERT(gtestext2);

  bool answr4 = (game_has_error(gtestext2, 1, 0) != ERROR_CODE);
  bool answr5 = (game_has_error(gtestext2, 0, 2) == ERROR_CODE);
  bool answr6 = (game_has_error(gtestext2, 4, 0) == ERROR_CODE);

  if ((answr4 || answr5 || answr6) == false) {
    game_delete(gtestext2);
    return false;
  }

  game_delete(gtestext2);
  */
// game_delete(gtestext2);
// return true;

// ********** TEST CHECK MOVE **********

bool test_game_check_move()
{
  game gtestext1 = game_new_empty_ext(4, 4, false, false);
  ASSERT(gtestext1);
  game gtestext2 = game_new_empty_ext(4, 4, true, false);
  ASSERT(gtestext2);

  uint i = 9, j = 9;
  square play = S_ONE;
  bool answr1 = (game_check_move(gtestext1, i, j, play) == false);
  bool answr2 = (game_check_move(gtestext2, i, j, play) == true);

  i = 0, j = 1;
  square playimmut = S_IMMUTABLE_ONE;
  game_set_square(gtestext1, i, j, playimmut);
  bool answr3 = (game_check_move(gtestext1, i, j, play) == false);

  i = 3;
  bool answr4 = (game_check_move(gtestext1, i, j, playimmut) == false);

  if ((answr1 || answr2 || answr3 || answr4) == false) {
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

  if (ok) {
    fprintf(stderr, "Test \"%s\" finished: SUCCESS\n", argv[1]);
    return EXIT_SUCCESS;
  }
  else {
    fprintf(stderr, "Test \"%s\" finished: FAILURE\n", argv[1]);
    return EXIT_FAILURE;
  }
}
