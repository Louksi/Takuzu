#define __USE_GNU
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// #include "game.h"
#include "game_ext.h"
#include "game_struct.h"

/* ******* Test Define ******** */

#define TEST_ROWS 6
#define TEST_COLS 8

/* ********** ASSERT ********** */

#define ASSERT(expr)                                                                  \
  do {                                                                                \
    if ((expr) == 0) {                                                                \
      fprintf(stderr, "[%s:%d] Assertion '%s' failed!\n", __FILE__, __LINE__, #expr); \
      abort();                                                                        \
    }                                                                                 \
  } while (0)

/* ********** GAME_NEW_EXT ******** */

bool test_game_new_ext()
{
  square squareArray[TEST_ROWS * TEST_COLS] = { S_ONE, S_EMPTY };

  game gtest = game_new_ext(TEST_ROWS, TEST_COLS, squareArray, false,
                            false);  // the grid is empty except on square (0,0) where it is 'b'
  ASSERT(gtest);

  // test nb_cols and nb_rows
  if (game_nb_cols(gtest) != TEST_COLS || game_nb_rows(gtest) != TEST_ROWS) {
    game_delete(gtest);
    return false;
  }

  bool isCorrectGame1, isCorrectGame2, isCorrectGame3;

  // other tests on the game
  isCorrectGame1 = (game_get_square(gtest, 0, 0) == S_ONE);               // test if (0,0) is 'b'
  isCorrectGame2 = (!game_is_unique(gtest) || !game_is_wrapping(gtest));  // test unique and wrapping parameters

  if (!isCorrectGame1 || !isCorrectGame2) {
    game_delete(gtest);
    return false;
  }
  // test that every square except (0,0) is empty
  for (int x = 0; x < TEST_ROWS; x++) {
    for (int y = 0; y < TEST_COLS; y++) {
      if (x != 0 && y != 0) {
        isCorrectGame3 = game_is_empty(gtest, x, y);
        if (!isCorrectGame3) {
          game_delete(gtest);
          return false;
        }
      }
    }
  }

  game_delete(gtest);
  return true;
}

/* ********** GAME_NEW_EMPTY_EXT ******** */

bool test_game_new_empty_ext()
{
  game gtest = game_new_empty_ext(TEST_ROWS, TEST_COLS, true, true);
  ASSERT(gtest);

  // test nb_cols and nb_rows
  if (game_nb_cols(gtest) != TEST_COLS || game_nb_rows(gtest) != TEST_ROWS) {
    game_delete(gtest);
    return false;
  }

  // test unique and wrapping parameters
  if (!game_is_unique(gtest) || !game_is_wrapping(gtest)) {
    game_delete(gtest);
    return false;
  }

  // test if the grid is empty
  for (int i = 0; i < TEST_ROWS; i++) {
    for (int j = 0; j < TEST_COLS; j++) {
      if (!game_is_empty(gtest, i, j)) {
        game_delete(gtest);
        return false;
      }
    }
  }

  game_delete(gtest);
  return true;
}

/* ********** GAME_NB_ROWS******** */

bool test_game_nb_rows()
{
  game gtest = game_new_empty_ext(8, 4, true, true);
  ASSERT(gtest);
  uint rows = game_nb_rows(gtest);
  game_delete(gtest);
  return (rows == 8);
}

/* ********** GAME_NB_COLS ******** */

bool test_game_nb_cols()
{
  game gtest = game_new_empty_ext(8, 4, true, true);
  ASSERT(gtest);
  uint cols = game_nb_cols(gtest);
  game_delete(gtest);
  return (cols == 4);
}

/* ********** GAME_WRAPPING ******** */

bool test_game_wrapping()
{
  // test for wrapping = true
  game gtest = game_new_empty_ext(8, 4, true, true);
  ASSERT(gtest);
  bool wrapping = game_is_wrapping(gtest);

  // test for wrapping = false
  game gtest2 = game_new_empty_ext(8, 4, false, true);
  ASSERT(gtest2);
  bool wrapping2 = game_is_wrapping(gtest2);

  game_delete(gtest);
  game_delete(gtest2);
  if (wrapping == false || wrapping2 == true) {
    return false;
  }
  return true;
}

/* ********** GAME_UNIQUE ******** */

bool test_game_unique()
{
  // test for unique = true
  game gtest = game_new_empty_ext(8, 4, true, true);
  ASSERT(gtest);
  bool unique = game_is_unique(gtest);

  // test for unique = false
  game gtest2 = game_new_empty_ext(8, 4, false, false);
  ASSERT(gtest2);
  bool unique2 = game_is_unique(gtest2);

  game_delete(gtest);
  game_delete(gtest2);
  if (unique == false || unique2 == true) {
    return false;
  }
  return true;
}

/* ********** GAME_UNDO ******** */

bool test_game_undo()
{
  game gtest = game_new_empty_ext(8, 4, false, false);
  ASSERT(gtest);

  // 1st case: if queue empty, the function does nothing
  game_undo(gtest);
  for (int i = 0; i < 8; i++) {
    for (int j = 0; j < 4; j++) {
      if (!game_is_empty(gtest, i, j)) {
        game_delete(gtest);
        return false;
      }
    }
  }

  // 2nd case: test if the function moves the undone move into the queue wasted
  game_play_move(gtest, 0, 1, S_ZERO);
  game_undo(gtest);
  game_redo(gtest);
  if (game_get_square(gtest, 0, 1) != S_ZERO) {
    game_delete(gtest);
    return false;
  }
  game_undo(gtest);

  // 3rd case: test if the function works for one undo
  game_play_move(gtest, 0, 1, S_ZERO);
  game_undo(gtest);
  if (game_get_square(gtest, 0, 1) != S_EMPTY) {
    game_delete(gtest);
    return false;
  }
  // 4th case: test if the function works for two undo at the same square
  game_play_move(gtest, 0, 1, S_ZERO);
  game_play_move(gtest, 0, 1, S_ONE);
  game_undo(gtest);
  game_undo(gtest);
  if (game_get_square(gtest, 0, 1) != S_EMPTY) {
    game_delete(gtest);
    return false;
  }

  // 5th case: test if the function works for two undo at different squares
  game_play_move(gtest, 1, 1, S_ZERO);
  game_play_move(gtest, 1, 2, S_ONE);
  game_undo(gtest);
  game_undo(gtest);

  if (game_get_square(gtest, 1, 1) != S_EMPTY || game_get_square(gtest, 1, 2) != S_EMPTY) {
    game_delete(gtest);
    return false;
  }

  // 6th case: test if the function works for one undo and gets the squareBefore
  game_play_move(gtest, 1, 1, S_ZERO);
  game_play_move(gtest, 1, 1, S_ONE);
  game_undo(gtest);

  if (game_get_square(gtest, 1, 1) != S_ZERO) {
    game_delete(gtest);
    return false;
  }

  game_delete(gtest);
  return true;
}

/* ********** GAME_REDO ******** */

bool test_game_redo()
{
  game gtest = game_new_empty_ext(8, 4, false, false);
  ASSERT(gtest);
  // 1st case: if queue empty, the function does nothing
  game_redo(gtest);
  for (int i = 0; i < 8; i++) {
    for (int j = 0; j < 4; j++) {
      if (!game_is_empty(gtest, i, j)) {
        game_delete(gtest);
        return false;
      }
    }
  }

  // 2nd case: test if the function moves the redone move into the queue movments
  game_play_move(gtest, 0, 1, S_ZERO);
  game_undo(gtest);
  game_redo(gtest);
  game_undo(gtest);
  if (game_get_square(gtest, 0, 1) != S_EMPTY) {
    game_delete(gtest);
    return false;
  }

  // 3rd case: test if the function works for one redo
  game_play_move(gtest, 0, 1, S_ZERO);

  game_undo(gtest);
  game_redo(gtest);
  if (game_get_square(gtest, 0, 1) != S_ZERO) {
    game_delete(gtest);
    return false;
  }

  // 4th case: test if the function works for two redo at the same square
  game_play_move(gtest, 2, 1, S_ZERO);
  game_play_move(gtest, 2, 1, S_ONE);
  game_undo(gtest);
  game_undo(gtest);
  game_redo(gtest);
  game_redo(gtest);
  if (game_get_square(gtest, 2, 1) != S_ONE) {
    game_delete(gtest);
    return false;
  }

  // 5th case: test if the function works for two redo at different squares
  game_play_move(gtest, 1, 1, S_ZERO);
  game_play_move(gtest, 1, 2, S_ONE);
  game_undo(gtest);
  game_undo(gtest);
  game_redo(gtest);
  game_redo(gtest);

  if (game_get_square(gtest, 1, 1) != S_ZERO || game_get_square(gtest, 1, 2) != S_ONE) {
    game_delete(gtest);
    return false;
  }

  // 6th case: test if the function works for one redo and gets the squareBefore
  game_play_move(gtest, 2, 2, S_ZERO);
  game_play_move(gtest, 2, 2, S_ONE);
  game_undo(gtest);
  game_undo(gtest);
  game_redo(gtest);

  if (game_get_square(gtest, 2, 2) != S_ZERO) {
    game_delete(gtest);
    return false;
  }

  game_redo(gtest);
  if (game_get_square(gtest, 2, 2) != S_ONE) {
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
