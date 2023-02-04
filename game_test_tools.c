#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game_tools.h"


/* ********** GAME_LOAD ******** */
bool test_game_load()
{
  // Loads one of the given files: file_default.txt
  game gfile = game_load("file_default.txt");

  // Checks that all the initialization parameters are correct
  bool answr1 = (game_nb_rows(gfile) == 6 || game_nb_cols(gfile) == 6 || game_is_wrapping(gfile) == false || game_is_unique(gfile) == false);

  // Checks if the game is well initialized (values of each box of the grid)
  square arrayDefault[36] = {S_EMPTY, S_IMMUTABLE_ONE,  S_IMMUTABLE_ZERO, S_EMPTY, S_EMPTY,          S_EMPTY,
                             S_EMPTY, S_EMPTY,          S_EMPTY,          S_EMPTY, S_EMPTY,          S_EMPTY,
                             S_EMPTY, S_IMMUTABLE_ZERO, S_EMPTY,          S_EMPTY, S_IMMUTABLE_ZERO, S_EMPTY,
                             S_EMPTY, S_IMMUTABLE_ZERO, S_IMMUTABLE_ONE,  S_EMPTY, S_EMPTY,          S_EMPTY,
                             S_EMPTY, S_EMPTY,          S_IMMUTABLE_ONE,  S_EMPTY, S_EMPTY,          S_IMMUTABLE_ZERO,
                             S_EMPTY, S_EMPTY,          S_EMPTY,          S_EMPTY, S_EMPTY,          S_IMMUTABLE_ZERO};
  game galt = game_new_ext(6, 6, arrayDefault, false, false);
  bool answr2 = game_equal(gfile, galt);

  if ((!answr1 || !answr2)){
    game_delete(gfile);
    game_delete(galt);
    return false;
  }
  game_delete(gfile);
  game_delete(galt);
  return true;
}

/* ********** GAME_SAVE ******** */
bool test_game_save()
{
  // Creates a game and saves it into 'tmpsave.txt' file
  square arrayTest[16] = {S_EMPTY, S_IMMUTABLE_ONE,  S_IMMUTABLE_ZERO, S_EMPTY,
                             S_EMPTY, S_EMPTY,          S_EMPTY,          S_EMPTY,
                             S_EMPTY, S_IMMUTABLE_ZERO, S_EMPTY,          S_EMPTY,
                             S_EMPTY, S_IMMUTABLE_ZERO, S_IMMUTABLE_ONE,  S_EMPTY};
  game gtest = game_new_ext(4, 4, arrayTest, true, false);
  game_save(gtest, "tmpsave.txt");

  // checks if the file exists


/////////////////////////


  // Loads one of the given files: file_default.txt
  game gfile = game_load("file_default.txt");

  // Checks that all the initialization parameters are correct
  bool answr1 = (game_nb_rows(gfile) == 6 || game_nb_cols(gfile) == 6 || game_is_wrapping(gfile) == false || game_is_unique(gfile) == false);

  // Checks if the game is well initialized (values of each box of the grid)
  square arrayDefault[36] = {S_EMPTY, S_IMMUTABLE_ONE,  S_IMMUTABLE_ZERO, S_EMPTY, S_EMPTY,          S_EMPTY,
                             S_EMPTY, S_EMPTY,          S_EMPTY,          S_EMPTY, S_EMPTY,          S_EMPTY,
                             S_EMPTY, S_IMMUTABLE_ZERO, S_EMPTY,          S_EMPTY, S_IMMUTABLE_ZERO, S_EMPTY,
                             S_EMPTY, S_IMMUTABLE_ZERO, S_IMMUTABLE_ONE,  S_EMPTY, S_EMPTY,          S_EMPTY,
                             S_EMPTY, S_EMPTY,          S_IMMUTABLE_ONE,  S_EMPTY, S_EMPTY,          S_IMMUTABLE_ZERO,
                             S_EMPTY, S_EMPTY,          S_EMPTY,          S_EMPTY, S_EMPTY,          S_IMMUTABLE_ZERO};
  game galt = game_new_ext(6, 6, arrayDefault, false, false);
  bool answr2 = game_equal(gfile, galt);

  if ((!answr1 || !answr2)){
    game_delete(gfile);
    game_delete(galt);
    return false;
  }
  game_delete(gfile);
  game_delete(galt);
  return true;
}

/* ********** USAGE ******** */

void usage(int argc, char* argv[])
{
  fprintf(stderr, "Usage: %s <testname> [<...>]\n", argv[0]);
  exit(EXIT_FAILURE);
}

/* ********** MAIN ROUTINE ******** */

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
