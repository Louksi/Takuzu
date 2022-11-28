#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"

/*           Have fun coding teammate o/          */
struct game_s {
   square tab[DEFAULT_SIZE][DEFAULT_SIZE];
};

void game_play_move(game g, uint i, uint j, square s) {
   if (g == NULL || i > DEFAULT_SIZE || j > DEFAULT_SIZE) {  // ou >= ?
      exit(EXIT_FAILURE);
   }
   if (s != S_EMPTY && s != S_ONE && s != S_ZERO) {
      exit(EXIT_FAILURE);
   }
   g->tab[i][j] = s;
};

bool game_is_over(cgame g) {
   if (g == NULL) {
      exit(EXIT_FAILURE);
   }
   int compt_h_zero = 0, compt_h_one = 0, compt_v_zero = 0, compt_v_one = 0;
   for (int i = 0; i < DEFAULT_SIZE; i++) {
      for (int j = 0; j < DEFAULT_SIZE; j++) {
         if (game_has_error(g, i, j)) {
            return false;
         }
         if (g->tab[i][j] == S_IMMUTABLE_ONE || g->tab[i][j] == S_ONE) {
            compt_h_one++;
         }
         if (g->tab[i][j] == S_IMMUTABLE_ZERO || g->tab[i][j] == S_ZERO) {
            compt_h_zero++;
         }

         if (g->tab[j][i] == S_IMMUTABLE_ONE || g->tab[j][i] == S_ONE) {
            compt_v_one++;
         }
         if (g->tab[j][i] == S_IMMUTABLE_ZERO || g->tab[j][i] == S_ZERO) {
            compt_v_zero++;
         }
         if (compt_h_one != compt_h_zero || compt_v_one != compt_v_zero) {
            return false;
         }
      }
      compt_h_one = 0, compt_h_zero = 0, compt_v_one = 0, compt_v_zero = 0;
   }

   return true;
}

void game_restart(game g) {
   if (g == NULL) {
      exit(EXIT_FAILURE);
   }
   for (int i = 0; i < DEFAULT_SIZE; i++) {
      for (int j = 0; j < DEFAULT_SIZE; j++) {
         if (g->tab[i][j] != S_IMMUTABLE_ONE && g->tab[i][j] != S_IMMUTABLE_ZERO) {
            g->tab[i][j] = S_EMPTY;
         }
      }
   }
}
// utiliser assert ou abort
// faire fonction check_params
void game_print(cgame g) {
   if (g == NULL) {
      exit(EXIT_FAILURE);
      // abort();
   }
   printf("  012345\n");
   printf("  ------\n");

   char c[5] = { ' ', 'w', 'b', 'W', 'B' };

   for (int i = 0; i < DEFAULT_SIZE; i++) {
      printf("%d |", i);
      for (int j = 0; j < DEFAULT_SIZE; j++) {
         printf("%c", c[g->tab[i][j]]);
      }
      printf("|\n");
   }
   printf("  ------\n");
}

game game_default(void) {
   game g = game_new_empty();
   if (g == NULL) {
      exit(EXIT_FAILURE);
   }
   int t[] = { 0, 1, S_IMMUTABLE_ONE,  0, 2, S_IMMUTABLE_ZERO, 2, 1, S_IMMUTABLE_ZERO,
               2, 4, S_IMMUTABLE_ZERO, 3, 1, S_IMMUTABLE_ZERO, 3, 2, S_IMMUTABLE_ONE,
               4, 2, S_IMMUTABLE_ONE,  4, 5, S_IMMUTABLE_ZERO, 5, 5, S_IMMUTABLE_ZERO };
   for (int i = 0; i < 9; i++) {
      g->tab[t[3 * i]][t[1 + 3 * i]] = t[2 + 3 * i];
   }
   return g;
}

game game_default_solution(void) {
   game g = game_new_empty();
   int t[] = { S_ZERO,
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
   int k = 0;
   for (int i = 0; i < DEFAULT_SIZE; i++) {
      for (int j = 0; j < DEFAULT_SIZE; j++) {
         g->tab[i][j] = t[k];
         k++;
      }
   }
   return g;
}