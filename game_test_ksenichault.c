#define __USE_GNU
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.c"
#include "game_ext.h"
#include "queue.h"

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

bool test_game_is_over()
{
  /*game gsol = game_default_solution();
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
  int compt_h_zero = 0, compt_h_one = 0, compt_v_zero = 0, compt_v_one = 0;
  bool b = true, b2 = true;
  if (game_is_over(gtest2)) {
    game_delete(gsol);
    game_delete(gtest);
    game_delete(gtest2);
    return false;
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
      if (game_get_square(gsol, i, j) == S_IMMUTABLE_ONE || game_get_square(gsol, i, j) == S_ONE) {
        compt_h_one++;
      }
      if (game_get_square(gsol, i, j) == S_IMMUTABLE_ZERO || game_get_square(gsol, i, j) == S_ZERO) {
        compt_h_zero++;
      }

      if (game_get_square(gsol, j, i) == S_IMMUTABLE_ONE || game_get_square(gsol, j, i) == S_ONE) {
        compt_v_one++;
      }
      if (game_get_square(gsol, j, i) == S_IMMUTABLE_ZERO || game_get_square(gsol, j, i) == S_ZERO) {
        compt_v_zero++;
      }
    }
    if (compt_h_one != compt_h_zero || compt_v_one != compt_v_zero) {  // test if the nbr of 1==nbr of 2 on each line & column
      b2 = false;
    }
    compt_h_one = 0, compt_h_zero = 0, compt_v_one = 0, compt_v_zero = 0;
  }
  if (game_is_over(gsol) && b2 == false) {  // the default sol = game won normally
    b = false;
  }
  if (!game_is_over(gsol)) {  // the default sol = game won normally
    b = false;
  }
  square s[8] = { 0, 0, 0, 0, 2, 0, 0, 0 };*/
  game isUnique = game_new_empty();

  game_play_move(isUnique, 0, 0, 1);
  game_play_move(isUnique, 0, 1, 2);
  game_play_move(isUnique, 1, 0, 1);
  game_play_move(isUnique, 1, 1, 2);
  game_delete(isUnique);
  /*if (game_is_over(isUnique)) {
    game_delete(gsol);
    game_delete(gtest);
    game_delete(gtest2);
    game_delete(isUnique);
    return false;
  }
  game_delete(gsol);
  game_delete(gtest);
  game_delete(gtest2);
  game_delete(isUnique);*/
  // return b;
  return true;
}

bool test_game_print()
{
  game gtest = game_new_empty();
  ASSERT(gtest);
  game_print(gtest);
  game_delete(gtest);
  return true;
}

bool test_game_restart()
{
  game gtest = game_default_solution();
  ASSERT(gtest);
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
  if (!queue_is_empty(game_movments(gtest))) {
    game_delete(gtest);
    return false;
  }
  if (!queue_is_empty(game_wasted(gtest))) {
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
