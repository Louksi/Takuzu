//#include "game_aux.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"

void game_print(cgame g) {
   if (g == NULL) abort();
   printf("   012345\n");
   printf("   ------\n");

   char c[5] = { ' ', 'w', 'b', 'W', 'B' };

   for (int i = 0; i < DEFAULT_SIZE; i++) {
      printf("%d |", i);
      for (int j = 0; j < DEFAULT_SIZE; j++) {
         printf("%c", c[game_get_square(g, i, j)]);
      }

      printf("|\n");
   }
   printf("   ------\n");
}

game game_default(void) {
   game g = game_new_empty();
   if (g == NULL) abort();
   int t[] = { 0, 1, S_IMMUTABLE_ONE,  0, 2, S_IMMUTABLE_ZERO, 2, 1, S_IMMUTABLE_ZERO,
               2, 4, S_IMMUTABLE_ZERO, 3, 1, S_IMMUTABLE_ZERO, 3, 2, S_IMMUTABLE_ONE,
               4, 2, S_IMMUTABLE_ONE,  4, 5, S_IMMUTABLE_ZERO, 5, 5, S_IMMUTABLE_ZERO };
   for (int i = 0; i < 9; i++) {
      game_set_square(g, t[3 * i], t[1 + 3 * i], t[2 + 3 * i]);
      // g->tab[t[3 * i]][t[1 + 3 * i]] = t[2 + 3 * i];
   }
   return g;
}

game game_default_solution(void) {
   // game g = game_new_empty();
   square t[] = { S_ZERO,
                  S_IMMUTABLE_ONE,
                  S_IMMUTABLE_ZERO,
                  S_ONE,
                  S_ZERO,
                  S_ONE,
                  S_ZERO,
                  S_ONE,
                  S_ONE,
                  S_ZERO,
                  S_ONE,
                  S_ZERO,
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
   /* int t[]={S_ZERO,S_IMMUTABLE_ONE,S_IMMUTABLE_ZERO,S_ONE,S_ZERO,S_ONE,
           S_ZERO, S_ONE, S_ONE, S_ZERO, S_ONE, S_ZERO,
           S_ONE, S_IMMUTABLE_ZERO, S_ZERO, S_ONE, S_IMMUTABLE_ZERO, S_ONE,
           S_ONE, S_IMMUTABLE_ZERO, S_IMMUTABLE_ONE, S_ZERO, S_ZERO, S_ONE,
           S_ZERO, S_ONE, S_IMMUTABLE_ONE, S_ZERO, S_ONE,S_IMMUTABLE_ZERO,
           S_ONE,S_ZERO,S_ZERO,S_ONE,S_ONE,S_IMMUTABLE_ZERO};*/
   game g = game_new(t);
   return g;
}