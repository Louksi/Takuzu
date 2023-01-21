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

/* ********** GAME_PLAY_MOVE ******** */

bool test_game_play_move()
{
  // Tests for a default game
  game gtest = game_default();
  ASSERT(gtest);

  // Plays a few moves and verify if the value in the square was updated
  game_play_move(gtest, 0, 0, S_ONE);
  if (game_get_square(gtest, 0, 0) != S_ONE) {
    game_delete(gtest);
    return false;
  }
  game_play_move(gtest, 1, 0, S_ZERO);
  if (game_get_square(gtest, 1, 0) != S_ZERO) {
    game_delete(gtest);
    return false;
  }
  game_play_move(gtest, 5, 4, S_ONE);
  if (game_get_square(gtest, 5, 4) != S_ONE) {
    game_delete(gtest);
    return false;
  }

  game_delete(gtest);
  return true;
}

/* ********** GAME_IS_OVER ******** */

bool test_game_is_over()
{
  game testSample1 = game_default_solution();
  game testSample2 = game_default();
  game testSample3 = game_copy(testSample1);
  game_play_move(testSample3, 0, 0, S_ONE);

  square gridUnique[16] = { S_ONE,  S_ZERO, S_ZERO, S_ONE,  S_ONE,  S_ZERO, S_ZERO, S_ONE,
                            S_ZERO, S_ONE,  S_ONE,  S_ZERO, S_ZERO, S_ONE,  S_ONE,  S_ZERO };

  game testSample4 = game_new_ext(4, 4, gridUnique, false, true);

  if (!game_is_over(testSample1) || game_is_over(testSample2) || game_is_over(testSample3) || game_is_over(testSample4)) {
    game_delete(testSample1);
    game_delete(testSample2);
    game_delete(testSample3);
    game_delete(testSample4);

    return false;
  }

  game_delete(testSample1);
  game_delete(testSample2);
  game_delete(testSample3);
  game_delete(testSample4);

  game testSample5 = game_new_empty_ext(4, 4, false, true);
  game_play_move(testSample5, 0, 0, S_ZERO);
  if (game_is_over(testSample5)) {
    game_delete(testSample5);
    return false;
  }
  game_delete(testSample5);
  return true;
}

/* ********** GAME_PRINT ******** */

bool test_game_print()
{
  // Prints a game with new_empty
  game gtest = game_new_empty();
  ASSERT(gtest);
  game_print(gtest);
  game_delete(gtest);

  // Prints a game with new_empty_ext
  game gtest2 = game_new_empty_ext(2, 4, true, true);
  ASSERT(gtest2);
  game_print(gtest2);
  game_delete(gtest2);

  return true;
}

/* ********** GAME_RESTART ******** */

bool test_game_restart()
{
  game gtest = game_default();
  ASSERT(gtest);

  // Plays a few moves
  game_play_move(gtest, 0, 0, S_ZERO);
  game_play_move(gtest, 1, 0, S_ZERO);
  game_play_move(gtest, 1, 1, S_ONE);
  game_play_move(gtest, 5, 3, S_ZERO);

  // Restarts the game
  game_restart(gtest);
  ASSERT(gtest);

  // Verifies that the queue movments was emptied and that calling undo does nothing
  game_undo(gtest);
  // Tests if all the squares (except IMMUTABLE squares) are EMPTY
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      if (game_get_square(gtest, i, j) != S_IMMUTABLE_ZERO && game_get_square(gtest, i, j) != S_IMMUTABLE_ONE) {
        if (game_get_square(gtest, i, j) != S_EMPTY) {
          game_delete(gtest);
          return false;
        }
      }
    }
  }

  // Verifies that the queue wasted was emptied and that calling redo does nothing
  game_redo(gtest);
  // Tests if all the squares (except IMMUTABLE squares) are EMPTY
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      if (game_get_square(gtest, i, j) != S_IMMUTABLE_ZERO && game_get_square(gtest, i, j) != S_IMMUTABLE_ONE) {
        if (game_get_square(gtest, i, j) != S_EMPTY) {
          game_delete(gtest);
          return false;
        }
      }
    }
  }
  game_delete(gtest);
  return true;
}

/* ********** GAME_DEFAULT ******** */

bool test_game_default()
{
  game gtest = game_default();

  // Tab filled with the coords (i,j) and the square supposed to be at (i,j)
  int default_tab[] = { 0, 1, S_IMMUTABLE_ONE,  0, 2, S_IMMUTABLE_ZERO, 2, 1, S_IMMUTABLE_ZERO,
                        2, 4, S_IMMUTABLE_ZERO, 3, 1, S_IMMUTABLE_ZERO, 3, 2, S_IMMUTABLE_ONE,
                        4, 2, S_IMMUTABLE_ONE,  4, 5, S_IMMUTABLE_ZERO, 5, 5, S_IMMUTABLE_ZERO };
  ASSERT(gtest);
  for (int i = 0; i < 9; i++) {
    if (game_get_square(gtest, default_tab[0 + 3 * i], default_tab[1 + 3 * i]) !=
        default_tab[2 + 3 * i]) {  // Compares the default game squares with the default_tab
      game_delete(gtest);
      return false;
    }
  }
  game_delete(gtest);
  return true;
}

/* ********** GAME_DEFAULT_SOLUTION ******** */

bool test_game_default_solution()
{
  // Creates a default_solution game and a default game to compare the 2
  game gdefault = game_default_solution();
  game gtest = game_default();
  ASSERT(gdefault);
  ASSERT(gtest);

  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      if (game_get_square(gtest, i, j) == S_IMMUTABLE_ONE || game_get_square(gtest, i, j) == S_IMMUTABLE_ZERO) {
        // tests if the IMMUTABLE squares are well placed
        if (game_get_square(gtest, i, j) != game_get_square(gdefault, i, j)) {
          game_delete(gdefault);
          game_delete(gtest);
          return false;
        }
      }
      // Tests if the squares are EMPTY or have an error
      else if (game_get_square(gdefault, i, j) == S_EMPTY || game_has_error(gdefault, i, j)) {
        game_delete(gdefault);
        game_delete(gtest);
        return false;
      }
    }
  }
  game_delete(gdefault);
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

  if (strcmp("dummy", argv[1]) == 0)
    ok = test_dummy();

  else if (strcmp("play_move", argv[1]) == 0)
    ok = test_game_play_move();

  else if (strcmp("is_over", argv[1]) == 0)
    ok = test_game_is_over();

  else if (strcmp("restart", argv[1]) == 0)
    ok = test_game_restart();

  else if (strcmp("print", argv[1]) == 0)
    ok = test_game_print();

  else if (strcmp("default", argv[1]) == 0)
    ok = test_game_default();

  else if (strcmp("default_solution", argv[1]) == 0)
    ok = test_game_default_solution();

  else {
    fprintf(stderr, "Error: test \"%s\" not found!\n", argv[1]);
    exit(EXIT_FAILURE);
  }

  // Print test result
  if (ok) {
    fprintf(stderr, "Test \"%s\" finished: SUCCESS\n", argv[1]);
    return EXIT_SUCCESS;
  }
  else {
    fprintf(stderr, "Test \"%s\" finished: FAILURE\n", argv[1]);
    return EXIT_FAILURE;
  }
}
