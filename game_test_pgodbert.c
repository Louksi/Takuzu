#define __USE_GNU
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game_ext.h"
#include "game_struct.h"

/* ********** ASSERT ********** */

#define ASSERT(expr)                                                                  \
  do {                                                                                \
    if ((expr) == 0) {                                                                \
      fprintf(stderr, "[%s:%d] Assertion '%s' failed!\n", __FILE__, __LINE__, #expr); \
      abort();                                                                        \
    }                                                                                 \
  } while (0)

/* *********** DUMMY TEST *********** */

bool test_dummy() { return true; }

/* ********** GAME_NEW ******** */

bool test_game_new()
{
  square squareArray[DEFAULT_SIZE * DEFAULT_SIZE] = { S_ONE, S_EMPTY };

  game gtest = game_new(squareArray);
  ASSERT(gtest);

  bool isCorrectGame;

  isCorrectGame = (game_get_square(gtest, 0, 0) == S_ONE);
  isCorrectGame = (gtest->movments != NULL && gtest->wasted != NULL);

  if (!isCorrectGame) {
    game_delete(gtest);
    return false;
  }
  for (int x = 0; x < DEFAULT_SIZE; x++) {
    for (int y = 0; y < DEFAULT_SIZE; y++) {
      if (x != 0 && y != 0) {
        isCorrectGame = game_is_empty(gtest, x, y);  // test if the square is Empty, if it is, then an error is detected
        if (!isCorrectGame) {
          game_delete(gtest);
          return false;
        }
      }
    }
  }
  if (game_is_unique(gtest) == true || game_is_wrapping(gtest) == true) {
    game_delete(gtest);
    return false;
  }
  game_delete(gtest);
  return true;
}
/* ********** GAME_NEW_EMPTY ******** */

bool test_game_new_empty()
{
  game gtest = game_new_empty();
  ASSERT(gtest);

  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      if (!game_is_empty(gtest, i, j)) return false;
    }
  }

  game_delete(gtest);
  return true;
}

/* ********** GAME_COPY ******** */

bool test_game_copy()
{
  game old = game_new_empty();
  ASSERT(old);
  game new = game_copy(old);
  ASSERT(new);
  bool test_result;

  if ((game_nb_cols(old) != game_nb_cols(new)) || (game_nb_rows(old) != game_nb_rows(new)) ||
      (game_is_wrapping(old) != game_is_wrapping(new)) || (game_is_unique(old) != game_is_unique(new)))
    test_result = false;
  else
    test_result = true;

  if (!test_result) {
    game_delete(old);
    game_delete(new);
    return false;
  }

  game old2 = game_new_empty_ext(4, 2, true, true);
  ASSERT(old2);
  game new2 = game_copy(old2);
  ASSERT(new2);

  if ((game_nb_cols(old2) != game_nb_cols(new2)) || (game_nb_rows(old2) != game_nb_rows(new2)) ||
      (game_is_wrapping(old2) != game_is_wrapping(new2)) || (game_is_unique(old2) != game_is_unique(new2)))
    test_result = false;
  else
    test_result = true;

  game_delete(old);
  game_delete(new);
  game_delete(old2);
  game_delete(new2);
  return test_result;
}

/* ********** GAME_EQUAL ******** */

bool test_game_equal()
{
  square array[DEFAULT_SIZE * DEFAULT_SIZE] = { S_ONE, S_EMPTY };
  square compArr1[DEFAULT_SIZE * DEFAULT_SIZE] = { S_IMMUTABLE_ONE, S_EMPTY };

  cgame gtest = game_new(array);
  cgame compare1 = game_new(array);
  cgame compare2 = game_new(compArr1);

  ASSERT(gtest);
  ASSERT(compare1);
  ASSERT(compare2);

  bool test_result;

  if (game_equal(gtest, compare1) && !game_equal(gtest, compare2))
    test_result = true;
  else
    test_result = false;

  game_delete((game)gtest);
  game_delete((game)compare1);
  game_delete((game)compare2);
  return test_result;
}

/* ********** GAME_DELETE ******** */

bool test_game_delete()
{
  game gtest = game_new_empty();
  ASSERT(gtest);
  game_delete(gtest);
  return true;
}

/* ********** GAME_SET_SQUARE ******** */

bool test_game_set_square()
{
  game gtest = game_new_empty();
  ASSERT(gtest);
  square valueToSetSquare = S_ONE;
  int x = rand() % (DEFAULT_SIZE - 1);
  int y = rand() % (DEFAULT_SIZE - 1);

  bool test_result;

  game_set_square(gtest, x, y, valueToSetSquare);

  if (game_get_square(gtest, x, y) == valueToSetSquare)
    test_result = true;
  else
    test_result = false;

  game_delete(gtest);
  return test_result;
}

/* ********** GAME_GET_SQUARE ******** */

bool test_game_get_square()
{
  game gtest = game_new_empty();
  ASSERT(gtest);
  square valueToSetSquare = S_ONE;
  int x = rand() % (DEFAULT_SIZE - 1);
  int y = rand() % (DEFAULT_SIZE - 1);

  bool test_result;

  game_set_square(gtest, x, y, valueToSetSquare);

  if (game_get_square(gtest, x, y) == valueToSetSquare)
    test_result = true;
  else
    test_result = false;

  game_delete(gtest);
  return test_result;
}

/* ********** USAGE ********** */

void usage(int argc, char* argv[])
{
  fprintf(stderr, "Usage: %s <testname> [<...>]\n", argv[0]);
  exit(EXIT_FAILURE);
}

/* ********** MAIN ROUTINE ********** */

int main(int argc, char* argv[])
{
  if (argc == 1) usage(argc, argv);

  // start test
  fprintf(stderr, "=> Start test \"%s\"\n", argv[1]);
  bool ok = false;

  if (strcmp("dummy", argv[1]) == 0)
    ok = test_dummy();

  else if (strcmp("game_new", argv[1]) == 0)
    ok = test_game_new();

  else if (strcmp("game_new_empty", argv[1]) == 0)
    ok = test_game_new_empty();

  else if (strcmp("game_copy", argv[1]) == 0)
    ok = test_game_copy();

  else if (strcmp("game_equal", argv[1]) == 0)
    ok = test_game_equal();

  else if (strcmp("game_delete", argv[1]) == 0)
    ok = test_game_delete();

  else if (strcmp("game_set_square", argv[1]) == 0)
    ok = test_game_set_square();

  else if (strcmp("game_get_square", argv[1]) == 0)
    ok = test_game_get_square();

  else {
    fprintf(stderr, "Error: test \"%s\" not found!\n", argv[1]);
    exit(EXIT_FAILURE);
  }

  // print of the tests results :
  if (ok) {
    fprintf(stderr, "Test \"%s\" finished: SUCCESS\n", argv[1]);
    return EXIT_SUCCESS;
  }
  else {
    fprintf(stderr, "Test \"%s\" finished: FAILURE\n", argv[1]);
    return EXIT_FAILURE;
  }
}
