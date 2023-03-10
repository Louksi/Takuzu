#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "game_aux.h"
#include "game_ext.h"
#include "game_tools.h"

/* ********** ASSERT ******** */

#define ASSERT(expr)                                                                  \
  do {                                                                                \
    if ((expr) == 0) {                                                                \
      fprintf(stderr, "[%s:%d] Assertion '%s' failed!\n", __FILE__, __LINE__, #expr); \
      abort();                                                                        \
    }                                                                                 \
  } while (0)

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
  printf("thisisgamesave\n");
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

/* ********** GAME_SOLVE ******** */
bool test_game_solve()
{
  // creates a basic default game
  game gtestdefault = game_default();
  ASSERT(gtestdefault);
  // printf("--------- game test default --------\n");
  // game_print(gtestdefault);
  // creates a basic empty game
  game gtestempty = game_new_empty_ext(4, 4, false, false);
  ASSERT(gtestempty);
  // printf("--------- game test empty --------\n");
  // game_print(gtestempty);
  // creates an extended game 4x4
  square array[16] = { S_ZERO,  S_ONE,   S_ZERO, S_ZERO,  S_EMPTY, S_ONE, S_ZERO, S_EMPTY,
                       S_EMPTY, S_EMPTY, S_ZERO, S_EMPTY, S_ONE,   S_ONE, S_ONE,  S_EMPTY };
  game gtestext1 = game_new_ext(4, 4, array, true, true);
  ASSERT(gtestext1);
  // printf("--------- game test ext1 --------\n");
  // game_print(gtestext1);

  // creates an empty extended game 6x6
  /* game gtestext2 = game_new_empty_ext(6, 6, false, false);
  ASSERT(gtestext2);
  printf("--------- game test ext2 --------\n");
  game_print(gtestext2);
 */
  // creates a non solvable game
  game gtestnotok = game_new_empty_ext(4, 4, false, false);
  ASSERT(gtestnotok);
  game_set_square(gtestnotok, 0, 0, S_IMMUTABLE_ZERO);
  game_set_square(gtestnotok, 0, 1, S_IMMUTABLE_ZERO);
  game_set_square(gtestnotok, 0, 3, S_IMMUTABLE_ZERO);
  // printf("--------- game test notok --------\n");
  // game_print(gtestnotok);

  // checks if the output of the function 'game_solve()' is correct according to the game we gave (all of them should be true
  // except gametestnotok)
  if ((!game_solve(gtestdefault)) || (!game_solve(gtestempty)) || (!game_solve(gtestext1)) || /* (!game_solve(gtestext2)) ||*/
      (game_solve(gtestnotok))) {
    game_delete(gtestdefault);
    game_delete(gtestempty);
    game_delete(gtestext1);
    // game_delete(gtestext2);
    game_delete(gtestnotok);
    return false;
  }

  // checks if the game (pointer) has been updated for the games that are solvable and not updated for the one that can't be
  // solved (gametestnotok)
  bool answr1 = ((game_is_over(gtestdefault)) && (game_is_over(gtestempty)) &&
                 (game_is_over(gtestext1)) /*&& (game_is_over(gtestext2))*/);
  bool answr2 = (game_is_over(gtestnotok));

  if ((!answr1) || (answr2)) {
    game_delete(gtestdefault);
    game_delete(gtestempty);
    game_delete(gtestext1);
    // game_delete(gtestext2);
    game_delete(gtestnotok);
    return false;
  }

  /* printf("\n--------- THE GAMES ARE NOW SOLVED (except notok) ------------\n");
  printf("--------- game test default --------\n");
  game_print(gtestdefault);
  printf("--------- game test empty --------\n");
  game_print(gtestempty);
  printf("--------- game test ext1 --------\n");
  game_print(gtestext1);
  printf("--------- game test ext2 --------\n");
  game_print(gtestext2);
  printf("--------- game test notok --------\n");
  game_print(gtestnotok); */

  game_delete(gtestdefault);
  game_delete(gtestempty);
  game_delete(gtestext1);
  // game_delete(gtestext2);
  game_delete(gtestnotok);
  return true;
}

/* ********** GAME_NB_SOLUTIONS ******** */

bool test_game_nb_solutions()
{
  // creates an empty extended game 4x4 with the unique contidion enabled
  game gtestext1 = game_new_empty_ext(4, 4, false, false);
  ASSERT(gtestext1);

  // creates a basic empty extended game 4x4 (no condition enabled)
  game gtestext2 = game_new_empty_ext(4, 4, false, true);
  ASSERT(gtestext2);

  // creates a basic default game
  // game gtestdefault = game_default();
  // ASSERT(gtestdefault);

  // creates a non solvable game
  game gtestnotok = game_new_empty_ext(4, 4, false, false);
  ASSERT(gtestnotok);
  game_set_square(gtestnotok, 0, 0, S_IMMUTABLE_ZERO);
  game_set_square(gtestnotok, 0, 1, S_IMMUTABLE_ZERO);
  game_set_square(gtestnotok, 0, 3, S_IMMUTABLE_ZERO);

  // we know we should find 90 solutions for an empty 4x4 basic game (gtestext1),
  //                        72 solutions for an empty 4x4 unique game (gtestext2),
  //                        1 solution for the default game (gtestdefault),
  //                        0 solution for a game that can't be solved (gtestnotok).
  bool answr1 = (game_nb_solutions(gtestext1) == 90);
  bool answr2 = (game_nb_solutions(gtestext2) == 72);
  // bool answr3 = (game_nb_solutions(gtestext1) == 1);
  bool answr4 = (game_nb_solutions(gtestnotok) == 0);

  if ((!answr1) || (!answr2) /*|| (!answr3)*/ || (!answr4)) {
    // game_delete(gtestdefault);
    game_delete(gtestext1);
    game_delete(gtestext2);
    game_delete(gtestnotok);
    return false;
  }

  // game_delete(gtestdefault);
  game_delete(gtestext1);
  game_delete(gtestext2);
  game_delete(gtestnotok);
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

  if (strcmp("load", argv[1]) == 0) {
    ok = test_game_load();
  }

  else if (strcmp("save", argv[1]) == 0) {
    ok = test_game_save();
  }

  else if (strcmp("solve", argv[1]) == 0) {
    ok = test_game_solve();
  }

  else if (strcmp("nb_solutions", argv[1]) == 0) {
    ok = test_game_nb_solutions();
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
