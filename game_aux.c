#include "game_aux.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game_ext.h"
#include "game_struct.h"

void game_print(cgame g)  // This function prints the game in its ascii format (hence, in the terminal) in order to provide
                          // somewhat of an interface to the player
{
  if (g == NULL) abort();

  printf("   ");

  for (int i = 0; i < game_nb_cols(g); i++) {
    printf("%d", i);
  }
  printf("\n");

  printf("   ");
  printf("%.*s\n", game_nb_cols(g), "-----------");  // Black magic stuff adding the correct amount of "-" on the bottom of the
                                                     // game ascii representation. The way it works is : you take a string
                                                     // composed of 10 "-" and the expression %.*S substract what's not needed
  char c[5] = { ' ', 'w', 'b', 'W', 'B' };  // char tab that makes correspond the square enum with their ascii representation

  for (int i = 0; i < game_nb_rows(g); i++) {
    printf("%d |", i);
    for (int j = 0; j < game_nb_cols(g); j++) {
      printf("%c", c[game_get_square(g, i, j)]);  // Prints out the correct char depending on the squareat position (i,j)
    }

    printf("|\n");
  }
  printf("   ");
  printf("%.*s\n", game_nb_cols(g), "-----------");  // Black magic stuff : second iteration
  printf("print ended\n");
}

game game_default(void)
{
  game g = game_new_empty();
  if (g == NULL) abort();
  int t[] = { 0, 1, S_IMMUTABLE_ONE,  0, 2, S_IMMUTABLE_ZERO, 2, 1, S_IMMUTABLE_ZERO,
              2, 4, S_IMMUTABLE_ZERO, 3, 1, S_IMMUTABLE_ZERO, 3, 2, S_IMMUTABLE_ONE,
              4, 2, S_IMMUTABLE_ONE,  4, 5, S_IMMUTABLE_ZERO, 5, 5, S_IMMUTABLE_ZERO };
  for (int i = 0; i < 9; i++) {
    game_set_square(g, t[3 * i], t[1 + 3 * i], t[2 + 3 * i]);
  }

  return g;
}

game game_default_solution(void)
{
  square default_tab[] = { S_ZERO,            //   012345
                           S_IMMUTABLE_ONE,   //   ------
                           S_IMMUTABLE_ZERO,  // 0 |wBWbwb|
                           S_ONE,             // 1 |wbbwbw|
                           S_ZERO,            // 2 |bWwbWb|
                           S_ONE,             // 3 |bWBwwb|
                           S_ZERO,            // 4 |wbBwbW|
                           S_ONE,             // 5 |bwwbbW|
                           S_ONE,             //  --------
                           S_ZERO,
                           S_ONE,
                           S_ZERO,  // above is what the default solution looks like once in game
                           S_ONE,
                           S_IMMUTABLE_ZERO,
                           S_ZERO,
                           S_ONE,
                           S_IMMUTABLE_ZERO,
                           S_ONE,
                           S_ONE,
                           S_IMMUTABLE_ZERO,
                           S_IMMUTABLE_ONE,
                           S_ZERO,
                           S_ZERO,
                           S_ONE,
                           S_ZERO,
                           S_ONE,
                           S_IMMUTABLE_ONE,
                           S_ZERO,
                           S_ONE,
                           S_IMMUTABLE_ZERO,
                           S_ONE,
                           S_ZERO,
                           S_ZERO,
                           S_ONE,
                           S_ONE,
                           S_IMMUTABLE_ZERO };

  game g = game_new(default_tab);
  if (g == NULL) abort();
  return g;
}