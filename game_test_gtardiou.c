#define __USE_GNU
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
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
  game gtest1 = game_new_empty();
  game gtest2 = game_new_empty_ext(2, 4, true, true);

  ASSERT(gtest1);
  ASSERT(gtest2);
  bool result1 = true, result2 = true, result3 = true;

  square play = S_ZERO;
  uint i = 0, j = 0;
  game_set_square(gtest1, i, j, play);
  game_set_square(gtest2, 0, 2, play);
  result1 = (game_get_number(gtest1, i, j) == 0);
  result2 = (game_get_number(gtest2, 2, 2) == 0);  // test if changecoords okay

  game_set_square(gtest1, 2, 2, S_ZERO);
  game_set_square(gtest1, 3, 2, S_ONE);
  if (game_get_number(gtest1, 2, 2) != 0 || game_get_number(gtest1, 3, 2) != 1 || game_get_number(gtest1, 1, 2) != -1) {
    result3 = false;
  }
  game_delete(gtest1);
  game_delete(gtest2);
  if (result1 == false || result2 == false || result3 == false) {
    return false;
  }
  return true;
}

// ********** TEST GET NEXT SQUARE **********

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

  i = 5;
  j = 3;
  dir = RIGHT;
  dist = 1;
  if (game_get_next_square(gtestext2, i, j, dir, dist) != game_get_square(gtestext2, 0, 0)) {
    game_delete(gtestext2);
    return false;
  }

  i = 0;
  j = 0;
  dir = LEFT;
  dist = 1;
  if (game_get_next_square(gtestext2, i, j, dir, dist) != game_get_square(gtestext2, 5, 3)) {
    game_delete(gtestext2);
    return false;
  }

  i = 0;
  j = 3;
  dir = RIGHT;
  dist = 1;
  if (game_get_next_square(gtestext2, i, j, dir, dist) != game_get_square(gtestext2, 5, 0)) {
    game_delete(gtestext2);
    return false;
  }

  i = 5;
  j = 0;
  dir = LEFT;
  dist = 1;
  if (game_get_next_square(gtestext2, i, j, dir, dist) != game_get_square(gtestext2, 0, 3)) {
    game_delete(gtestext2);
    return false;
  }

  game_delete(gtestext1);
  game_delete(gtestext2);
  return true;
}

// ********** TEST GET NEXT NUMBER **********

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

  i = 5;
  j = 3;
  dir = RIGHT;
  dist = 1;
  if (game_get_next_number(gtestext2, i, j, dir, dist) != game_get_number(gtestext2, 0, 0)) {
    game_delete(gtestext2);
    return false;
  }

  i = 0;
  j = 0;
  dir = LEFT;
  dist = 1;
  if (game_get_next_number(gtestext2, i, j, dir, dist) != game_get_number(gtestext2, 5, 3)) {
    game_delete(gtestext2);
    return false;
  }

  i = 0;
  j = 3;
  dir = RIGHT;
  dist = 1;
  if (game_get_next_number(gtestext2, i, j, dir, dist) != game_get_number(gtestext2, 5, 0)) {
    game_delete(gtestext2);
    return false;
  }

  i = 5;
  j = 0;
  dir = LEFT;
  dist = 1;
  if (game_get_next_number(gtestext2, i, j, dir, dist) != game_get_number(gtestext2, 0, 3)) {
    game_delete(gtestext2);
    return false;
  }

  game_delete(gtestext1);
  game_delete(gtestext2);
  return true;
}

// ********** TEST IS EMPTY **********

bool test_game_is_empty()
{
  game gtestext1 = game_new_empty_ext(6, 4, false, false);
  ASSERT(gtestext1);

  uint j = 0, i = 0;
  square play = S_EMPTY;
  game_set_square(gtestext1, i, j, play);

  bool answr = game_is_empty(gtestext1, i, j);

  if (answr == false) {
    game_delete(gtestext1);
    return false;
  }

  play = S_ZERO;
  game_set_square(gtestext1, i, j, play);

  bool answr2 = game_is_empty(gtestext1, i, j);

  if (answr2 == true) {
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

  j = 6;
  bool answr4 = game_is_immutable(gtestext1, i, j);

  i = 6;
  j = 2;
  bool answr5 = game_is_immutable(gtestext1, i, j);

  if ((answr || answr3 || answr4 || answr5) == false || answr2 == true) {
    game_delete(gtestext1);
    return EXIT_FAILURE;
  }

  game_delete(gtestext1);
  return true;
}

// ********** TEST HAS ERROR **********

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

// ********** TEST CHECK MOVE **********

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
