#define __USE_GNU
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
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

/* *********** TEST *********** */

bool test_game_new_ext()
{
  // to do : modif squareArray et suite de la fonction
  square squareArray[2 * 3] = { S_ONE, S_EMPTY, S_ZERO, S_ONE, S_EMPTY, S_EMPTY };

  game gtest = game_new_ext(2, 3, squareArray, true, true);
  ASSERT(gtest);
  if (gtest->width != 3 || gtest->height != 2 || gtest->wrapping != true || gtest->unique != true) {
    game_delete(gtest);
    return false;
  }
  for (int i = 0; i < gtest->height; i++) {
    for (int j = 0; j < gtest->width; j++) {
      if (game_get_square(gtest, i, j) != squareArray[i * gtest->width + j]) {
        game_delete(gtest);
        return false;
      }
    }
  }
  if (game_nb_rows(gtest) != 2 || game_nb_cols(gtest) != 3 || game_is_wrapping(gtest) != true ||
      game_is_unique(gtest) != true) {
    game_delete(gtest);
    return false;
  }
  game_delete(gtest);
  return true;
}

bool test_game_new_empty_ext()
{
  game gtest = game_new_empty_ext(5, 4, true, true);
  ASSERT(gtest);

  if (gtest->width != 4 || gtest->height != 5 || gtest->wrapping != true || gtest->unique != true) {
    game_delete(gtest);
    return false;
  }
  for (int i = 0; i < gtest->height; i++) {
    for (int j = 0; j < gtest->width; j++) {
      if (!game_is_empty(gtest, i, j)) {
        game_delete(gtest);
        return false;
      }
    }
  }

  game_delete(gtest);
  return true;
}

bool test_game_nb_rows()
{
  game gtest = game_new_empty_ext(8, 4, true, true);
  ASSERT(gtest);
  uint rows = game_nb_rows(gtest);
  game_delete(gtest);
  return (rows == 8);
}

bool test_game_nb_cols()
{
  game gtest = game_new_empty_ext(8, 4, true, true);
  ASSERT(gtest);
  uint cols = game_nb_cols(gtest);
  game_delete(gtest);
  return (cols == 4);
}

bool test_game_wrapping()
{
  game gtest = game_new_empty_ext(8, 4, true, true);
  ASSERT(gtest);
  uint wrapping = game_is_wrapping(gtest);
  game_delete(gtest);
  return (wrapping == true);
}

bool test_game_unique()
{
  game gtest = game_new_empty_ext(8, 4, true, true);
  ASSERT(gtest);
  uint unique = game_is_unique(gtest);
  game_delete(gtest);
  return (unique == true);
}

bool test_game_undo()
{
  game gtest = game_new_empty_ext(8, 4, false, false);
  ASSERT(gtest);

  game gtest2 = game_new_empty_ext(8, 4, false, false);
  ASSERT(gtest2);
  game_undo(gtest2);
  for (int i = 0; i < 8; i++) {
    for (int j = 0; j < 4; j++) {
      if (!game_is_empty(gtest, i, j)) {
        game_delete(gtest);
        game_delete(gtest2);
        return false;
      }
    }
  }

  // TEST ONE UNDO
  game_play_move(gtest, 0, 1, S_ZERO);
  game_undo(gtest);
  if (game_get_square(gtest, 0, 1) != S_EMPTY) {
    game_delete(gtest);
    game_delete(gtest2);
    return false;
  }

  // TEST TWO UNDO SAME PLACE
  game_play_move(gtest, 0, 1, S_ZERO);
  game_play_move(gtest, 0, 1, S_ONE);
  game_undo(gtest);
  game_undo(gtest);
  if (game_get_square(gtest, 0, 1) != S_EMPTY) {
    game_delete(gtest);
    game_delete(gtest2);
    return false;
  }

  // TEST TWO UNDO DIFFERENT PLACE
  game_play_move(gtest, 1, 1, S_ZERO);
  game_play_move(gtest, 1, 2, S_ONE);
  game_undo(gtest);
  game_undo(gtest);

  if (game_get_square(gtest, 1, 1) != S_EMPTY || game_get_square(gtest, 1, 2) != S_EMPTY) {
    game_delete(gtest);
    game_delete(gtest2);
    return false;
  }

  // TEST ONE UNDO ON 2 MOVES
  game_play_move(gtest, 1, 1, S_ZERO);
  game_play_move(gtest, 1, 1, S_ONE);
  game_undo(gtest);

  if (game_get_square(gtest, 1, 1) != S_ZERO) {
    game_delete(gtest);
    game_delete(gtest2);
    return false;
  }

  game_delete(gtest);
  game_delete(gtest2);
  return true;
}

bool test_game_redo()
{
  game gtest = game_new_empty_ext(8, 4, true, true);
  ASSERT(gtest);
  game_play_move(gtest, 0, 1, 1);
  game_play_move(gtest, 0, 1, 2);
  game_undo(gtest);
  game_play_move(gtest, 0, 1, 2);
  game_undo(gtest);
  game_redo(gtest);

  if (game_get_square(gtest, 0, 1) != 2) {
    game_delete(gtest);
    return false;
  }
  game_undo(gtest);
  game_undo(gtest);
  game_redo(gtest);
  if (game_get_square(gtest, 0, 1) != 1) {
    game_delete(gtest);
    return false;
  }
  game_delete(gtest);
  return true;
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

  if (strcmp("new_ext", argv[1]) == 0)
    ok = test_game_new_ext();

  else if (strcmp("new_empty_ext", argv[1]) == 0)
    ok = test_game_new_empty_ext();

  else if (strcmp("nb_rows", argv[1]) == 0)
    ok = test_game_nb_rows();

  else if (strcmp("nb_cols", argv[1]) == 0)
    ok = test_game_nb_cols();

  else if (strcmp("wrapping", argv[1]) == 0)
    ok = test_game_wrapping();

  else if (strcmp("unique", argv[1]) == 0)
    ok = test_game_unique();

  else if (strcmp("undo", argv[1]) == 0)
    ok = test_game_undo();

  else if (strcmp("redo", argv[1]) == 0)
    ok = test_game_redo();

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
