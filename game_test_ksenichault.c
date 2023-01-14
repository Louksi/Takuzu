#define __USE_GNU
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// #include "game.h"
// #include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"
// #include "queue.h"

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

// TO DO LIST
// game_play_move DONE
// game_is_over DONE
// game_restart DONE
// game_print DONE
// game_default DONE
// game_default_solution DONE

bool test_game_play_move()
{
  game gtest = game_default();
  ASSERT(gtest);

  game_play_move(gtest, 0, 0, S_ONE);
  if (game_get_square(gtest, 0, 0) != S_ONE) {
    game_delete(gtest);
    return false;
  }
  /*if (queue_length(game_movments(gtest)) != 1 || queue_length(game_wasted(gtest)) != 0) {
    game_delete(gtest);
    return false;
  }
  game_play_move(gtest, 1, 0, S_ZERO);
  if (game_get_square(gtest, 1, 0) != S_ZERO) {
    game_delete(gtest);
    return false;
  }
  if (queue_length(game_movments(gtest)) != 2 || queue_length(game_wasted(gtest)) != 0) {
    game_delete(gtest);
    return false;
  }
  game_play_move(gtest, 5, 4, S_ONE);
  if (game_get_square(gtest, 5, 4) != S_ONE) {
    game_delete(gtest);
    return false;
  }
  if (queue_length(game_movments(gtest)) != 3 || queue_length(game_wasted(gtest)) != 0) {
    game_delete(gtest);
    return false;
  }

  game gWrapped = game_new_empty_ext(4, 4, true, false);
  ASSERT(gWrapped);

  game_play_move(gWrapped, 6, 0, S_ONE);
  if (game_get_square(gWrapped, 2, 0) != S_ONE) {
    game_delete(gtest);
    game_delete(gWrapped);
    return false;
  }
  if (queue_length(game_movments(gWrapped)) != 1 || queue_length(game_wasted(gWrapped)) != 0) {
    game_delete(gtest);
    game_delete(gWrapped);
    return false;
  }
  game_play_move(gWrapped, 0, 5, S_ZERO);
  if (game_get_square(gWrapped, 0, 1) != S_ZERO) {
    game_delete(gtest);
    game_delete(gWrapped);
    return false;
  }
  if (queue_length(game_movments(gWrapped)) != 2 || queue_length(game_wasted(gWrapped)) != 0) {
    game_delete(gtest);
    game_delete(gWrapped);
    return false;
  }*/
  game_delete(gtest);
  // game_delete(gWrapped);
  return true;
}

bool test_game_is_over()
{
  game h = game_new_empty_ext(DEFAULT_SIZE, DEFAULT_SIZE, false, false);

  if (game_is_over(h) != false) {
    game_delete(h);
    return EXIT_FAILURE;
  }
  game_delete(h);

  game g = game_default_solution();

  if (game_is_over(g) == false) {
    game_delete(g);
    return EXIT_FAILURE;
  }

  game_delete(g);

  square tab[36] = {S_ZERO,
                    S_IMMUTABLE_ONE,
                    S_IMMUTABLE_ONE,
                    S_ZERO,
                    S_ZERO,
                    S_IMMUTABLE_ONE,
                    S_ZERO,
                    S_ONE,
                    S_IMMUTABLE_ONE,
                    S_ZERO,
                    S_ZERO,
                    S_ONE,
                    S_IMMUTABLE_ZERO,
                    S_ZERO,
                    S_ONE,
                    S_IMMUTABLE_ONE,
                    S_IMMUTABLE_ONE,
                    S_ZERO,
                    S_ONE,
                    S_ONE,
                    S_ZERO,
                    S_ZERO,
                    S_ZERO,
                    S_ONE,
                    S_ONE,
                    S_IMMUTABLE_ZERO,
                    S_IMMUTABLE_ZERO,
                    S_ONE,
                    S_ONE,
                    S_IMMUTABLE_ZERO,
                    S_IMMUTABLE_ONE,
                    S_ZERO,
                    S_ZERO,
                    S_ONE,
                    S_ONE,
                    S_ZERO};

  game false_3 = game_new_ext(DEFAULT_SIZE, DEFAULT_SIZE, tab, false, false);
  if (game_is_over(false_3)) {
    game_delete(false_3);
    return EXIT_FAILURE;
  }

  game_delete(false_3);

  square tab_unique[36] = {S_ONE,
                           S_ZERO,
                           S_ZERO,
                           S_IMMUTABLE_ONE,
                           S_ONE,
                           S_IMMUTABLE_ZERO,
                           S_ONE,
                           S_ZERO,
                           S_ZERO,
                           S_ONE,
                           S_IMMUTABLE_ONE,
                           S_IMMUTABLE_ZERO,
                           S_ZERO,
                           S_IMMUTABLE_ONE,
                           S_ONE,
                           S_ZERO,
                           S_IMMUTABLE_ZERO,
                           S_ONE,
                           S_ONE,
                           S_ZERO,
                           S_ZERO,
                           S_ONE,
                           S_IMMUTABLE_ONE,
                           S_IMMUTABLE_ZERO,
                           S_ZERO,
                           S_IMMUTABLE_ONE,
                           S_ONE,
                           S_ZERO,
                           S_IMMUTABLE_ZERO,
                           S_ONE,
                           S_ZERO,
                           S_IMMUTABLE_ONE,
                           S_ONE,
                           S_ZERO,
                           S_IMMUTABLE_ZERO,
                           S_ONE};

  game game_unique = game_new_ext(6, 6, tab_unique, false, true);

  if (game_is_over(game_unique)) {
    game_delete(game_unique);
    return EXIT_FAILURE;
  }
  game_delete(game_unique);
  return EXIT_SUCCESS;
}

    /*game testSample1 = game_default_solution();
    game testSample2 = game_default();
    game testSample3 = game_copy(testSample1);
    game_play_move(testSample3, 0 ,0, S_ONE);

    square gridUnique[16] = {S_ONE, S_ZERO, S_ZERO, S_ONE,
                             S_ONE, S_ZERO, S_ZERO, S_ONE,
                             S_ZERO,S_ONE , S_ONE, S_ZERO,
                             S_ZERO,S_ONE , S_ONE, S_ZERO};

    game testSample4 = game_new_ext(4, 4, gridUnique, false, true);

    if(!game_is_over(testSample1) || game_is_over(testSample2) || game_is_over(testSample3) || game_is_over(testSample4))
    {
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

    return true;
}/*
/*
  game gsol = game_default_solution();
  game gtest = game_copy(gsol);
  game gtest2 = game_copy(gsol);

  ASSERT(gsol);
  ASSERT(gtest);
  ASSERT(gtest2);
  game_play_move(gtest, 0, 0, S_ONE);

  game_play_move(gtest2, 0, 3, S_ZERO);
  game_play_move(gtest2, 0, 0, S_ONE);
  game_play_move(gtest2, 3, 0, S_ZERO);
  game_play_move(gtest2, 3, 3, S_ONE);

  bool b = true, b2 = true;
  if (game_is_over(gtest) || game_is_over(gtest2)) {
    b = false;
  }
  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      if (game_has_error(gsol, i, j) && game_is_over(gsol)) {
        b = false;
      }
      if (game_has_error(gtest, i, j) && game_is_over(gtest)) {
        b = false;
      }
      if (game_has_error(gtest2, i, j) && game_is_over(gtest2)) {
        b = false;
      }
      int valueX = game_get_number(gsol, i, j);
      int cptI = 0;
      int cptJ = 0;

      for (int indexhei = 0; indexhei < game_nb_rows(gsol); indexhei++) {
        cptI += (game_get_number(gsol, indexhei, j) == valueX);
      }
      for (int indexwid = 0; indexwid < game_nb_cols(gsol); indexwid++) {
        cptJ += (game_get_number(gsol, i, indexwid) == valueX);
      }
      if (cptI > game_nb_rows(gsol) / 2 || cptJ > game_nb_cols(gsol) / 2) {
        b2 = false;
      }
    }
  }
  if (game_is_over(gsol) && b2 == false) {  // the default sol = game won normally
    b = false;
  }
  if (!game_is_over(gsol)) {  // the default sol = game won normally
    b = false;
  }
  square s[16] = { S_ZERO, S_ONE,  S_ZERO, S_ONE,  S_ZERO, S_ONE, S_ZERO, S_ONE,
                   S_ONE,  S_ZERO, S_ONE,  S_ZERO, S_ONE,  S_ONE, S_ZERO, S_ONE };
  game isUnique = game_new_ext(4, 4, s, false, true);
  game isNotUnique = game_new_ext(4, 4, s, false, false);
  ASSERT(isUnique);

  if (game_is_over(isUnique) && game_is_over(isNotUnique)) {
    b = false;
  }

  for (int i = 0; i < game_nb_rows(isUnique); i++) {
    for (int j = 0; j < game_nb_cols(isUnique); j++) {
      if (game_is_unique(isUnique)) {
        if (col_is_full(isUnique, j)) {
          if (!is_unique_col(isUnique, j) && game_is_over(isUnique)) {
            return false;
          }
        }
        if (row_is_full(isUnique, i)) {
          if (!is_unique_row(isUnique, i) && game_is_over(isUnique)) {
            return false;
          }
        }
      }
    }
  }

  square s[8] = { 1, 2, 1, 2, 1, 2, 1, 2 };
  game isUnique = game_new_ext(2, 4, s, false, true);
  ASSERT(isUnique);
  if (game_is_unique(isUnique) && game_is_over(isUnique)) {
    b = false;
  }

  square s2[16] = { 1, 1, 2, 2, 1, 2, 2, 1, 2, 2, 1, 1, 2, 1, 1, 2 };
  game isWrapped = game_new_ext(2, 8, s2, true, false);
  ASSERT(isWrapped);

  if (game_is_over(isWrapped)) {
    b = false;
  }
  game_delete(gsol);
  game_delete(gtest);
  game_delete(gtest2);
  game_delete(isUnique);
  game_delete(isWrapped);
  return b;*/

bool test_game_print()
{
  game gtest = game_new_empty();
  ASSERT(gtest);
  game_print(gtest);
  game_delete(gtest);
  game gtest2 = game_new_empty_ext(2, 4, true, true);
  ASSERT(gtest2);
  game_print(gtest2);
  game_delete(gtest2);
  return true;
}

bool test_game_restart()
{
  game gtest = game_default();
  ASSERT(gtest);
  game_play_move(gtest, 0, 0, S_ZERO);
  game_play_move(gtest, 1, 0, S_ZERO);
  game_play_move(gtest, 1, 1, S_ONE);
  game_play_move(gtest, 5, 3, S_ZERO);

  game_restart(gtest);
  ASSERT(gtest);
  // test if all the squares (except immutable) are empty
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
  if (!queue_is_empty(gtest->wasted)) {
    game_delete(gtest);
    return false;
  }
  if (!queue_is_empty(gtest->movments)) {
    game_delete(gtest);
    return false;
  }
  game_delete(gtest);
  return true;
}

bool test_game_default()
{
  game gtest = game_default();
  int tab[] = { 0, 1, S_IMMUTABLE_ONE,  0, 2, S_IMMUTABLE_ZERO, 2, 1, S_IMMUTABLE_ZERO,
                2, 4, S_IMMUTABLE_ZERO, 3, 1, S_IMMUTABLE_ZERO, 3, 2, S_IMMUTABLE_ONE,
                4, 2, S_IMMUTABLE_ONE,  4, 5, S_IMMUTABLE_ZERO, 5, 5, S_IMMUTABLE_ZERO };
  ASSERT(gtest);
  for (int i = 0; i < 9; i++) {
    if (game_get_square(gtest, tab[0 + 3 * i], tab[1 + 3 * i]) != tab[2 + 3 * i]) {
      game_delete(gtest);
      return false;
    }
  }
  game_delete(gtest);
  return true;
}

bool test_game_default_solution()
{
  game gdefault = game_default_solution();
  game gtest = game_default();
  ASSERT(gdefault);
  ASSERT(gtest);

  for (int i = 0; i < DEFAULT_SIZE; i++) {
    for (int j = 0; j < DEFAULT_SIZE; j++) {
      if (game_get_square(gtest, i, j) == S_IMMUTABLE_ONE || game_get_square(gtest, i, j) == S_IMMUTABLE_ZERO) {
        if (game_get_square(gtest, i, j) != game_get_square(gdefault, i, j)) {
          game_delete(gdefault);
          game_delete(gtest);
          return false;
        }
      }

      else if (game_get_square(gdefault, i, j) == S_EMPTY ||
               game_has_error(gdefault, i, j)) {  // test if there is an empty square, if yes, false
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
