#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "game_aux.h"
#include "game_ext.h"
#include "game_tools.h"

/* ********** GAME_LOAD ******** */
bool test_game_load()
{
  // Loads one of the given files: file_default.txt
  game gfile = game_load("../file_default.txt");

  // Checks that all the initialization parameters are correct
  bool answr1 = (game_nb_rows(gfile) == 6 || game_nb_cols(gfile) == 6 || game_is_wrapping(gfile) == false ||
                 game_is_unique(gfile) == false);
  // Checks if the game is well initialized (values of each box of the grid)
  square arrayDefault[36] = { S_EMPTY, S_IMMUTABLE_ONE,  S_IMMUTABLE_ZERO, S_EMPTY, S_EMPTY,          S_EMPTY,
                              S_EMPTY, S_EMPTY,          S_EMPTY,          S_EMPTY, S_EMPTY,          S_EMPTY,
                              S_EMPTY, S_IMMUTABLE_ZERO, S_EMPTY,          S_EMPTY, S_IMMUTABLE_ZERO, S_EMPTY,
                              S_EMPTY, S_IMMUTABLE_ZERO, S_IMMUTABLE_ONE,  S_EMPTY, S_EMPTY,          S_EMPTY,
                              S_EMPTY, S_EMPTY,          S_IMMUTABLE_ONE,  S_EMPTY, S_EMPTY,          S_IMMUTABLE_ZERO,
                              S_EMPTY, S_EMPTY,          S_EMPTY,          S_EMPTY, S_EMPTY,          S_IMMUTABLE_ZERO };
  game galt = game_new_ext(6, 6, arrayDefault, false, false);
  bool answr2 = game_equal(gfile, galt);

  if ((!answr1 || !answr2)) {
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
  square arrayTest[16] = { S_EMPTY, S_IMMUTABLE_ONE,  S_IMMUTABLE_ZERO, S_EMPTY,          S_EMPTY, S_EMPTY,
                           S_EMPTY, S_EMPTY,          S_EMPTY,          S_IMMUTABLE_ZERO, S_EMPTY, S_EMPTY,
                           S_EMPTY, S_IMMUTABLE_ZERO, S_IMMUTABLE_ONE,  S_EMPTY };
  game gtest = game_new_ext(4, 4, arrayTest, true, false);
  game_save(gtest, "tmpsave.txt");

  // Checks if the file exists
  // The access function checks if we can access a file according to the given mode argument. Here, the argument 'F_OK' is the
  // mode that checks if the file exists We can replace 'F_OK' by for instance 'R_OK': if the file can be read, or 'W_OK': if we
  // can write to the file. In order to use this function, we included unistd.h
  bool answr1 = (access("tmpsave.txt", F_OK) == 0);

  // Plays a move and saves, and creates a similar new game
  // Then checks if the saved game is equal to the new one
  game gcopy = game_copy(gtest);
  game_play_move(gtest, 0, 0, S_ONE);
  game_play_move(gcopy, 0, 0, S_ONE);
  game_save(gtest, "tmpsave.txt");
  game gload = game_load("tmpsave.txt");

  bool answr2 = game_equal(gload, gcopy);

  if ((!answr1 || !answr2)) {
    game_delete(gtest);
    game_delete(gcopy);
    game_delete(gload);
    return false;
  }
  game_delete(gtest);
  game_delete(gcopy);
  game_delete(gload);
  return true;
}

// TODO

// Pas sûr qu'on ait besoin de faire le test sur cette fonction parce qu'en soit c'est pas dans le .h masi pour le coverage...
bool test_game_solver(){
  return true;
  
}

bool test_game_solve(){
  return true;

  // faire un game (default ou un avec un tableau fait à la main)
  // en faire un autre qui peut pas être résolu

  // check si la solution donée par game_solve avec le game OK est bien une solution (is over = true)
  // du coup on check aussi si le game a bien été updated
  
  // check si on ne trouve pas de soklutions pour le game NOTOK 
  // et là on check si le game n'a pas été updated

}

bool test_game_nb_solutions(){
  return true;

  // faire un game (default ou un avec un tableau fait à la main)
  // en faire un autre qui peut pas être résolu

  // check si le nb de solutions avec OK est correct (avec ET sans les extensions)
  // check si le game NOTOK n'a bel et bien aucune solution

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

  if (strcmp("game_load", argv[1]) == 0) {
    ok = test_game_load();
  }

  else if (strcmp("game_save", argv[1]) == 0) {
    ok = test_game_save();
  }

  else if (strcmp("game_solver", argv[1]) == 0) {
    ok = test_game_save();
  }

  else if (strcmp("game_solve", argv[1]) == 0) {
    ok = test_game_save();
  }

  else if (strcmp("game_nb_solutions", argv[1]) == 0) {
    ok = test_game_save();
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
