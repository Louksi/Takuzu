
#include "game.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game_aux.h"

struct game_s {
   square tab[DEFAULT_SIZE][DEFAULT_SIZE];
};

game game_new(square* squares) {
   if (squares == NULL) abort();

   game newGame = (game)malloc(sizeof(struct game_s));

   if (newGame == NULL) abort();
   int size = DEFAULT_SIZE;
   for (int i = 0; i < size; i++) {
      for (int j = 0; j < size; j++) {
         newGame->tab[i][j] = squares[j * size + i];
      }
   }

   return newGame;
}

game game_new_empty(void) {
   game newGame = (game)malloc(sizeof(struct game_s));

   if (newGame == NULL) abort();
   int size = DEFAULT_SIZE;
   for (int i = 0; i < size; i++) {
      for (int j = 0; j < size; j++) {
         newGame->tab[i][j] = S_EMPTY;
      }
   }

   return newGame;
}

game game_copy(cgame g) {
   game copy = (game)malloc(sizeof(struct game_s));

   if (g == NULL || copy == NULL) abort();

   int size = DEFAULT_SIZE;
   for (int i = 0; i < size; i++) {
      for (int j = 0; j < size; j++) {
         copy->tab[i][j] = g->tab[i][j];
      }
   }

   return copy;
}

bool game_equal(cgame g1, cgame g2) {
   if (g1 == NULL || g2 == NULL) abort();

   int size = DEFAULT_SIZE;

   for (int i = 0; i < size; i++) {
      for (int j = 0; j < size; j++) {
         if (g1->tab[i][j] != g2->tab[i][j]) return false;
      }
   }

   return true;
}

void game_delete(game g) {
   if (g != NULL) free(g);
}

void game_set_square(game g, uint i, uint j, square s) {
   if (g == NULL || i > DEFAULT_SIZE || j > DEFAULT_SIZE) abort();

   g->tab[i][j] = s;
}

square game_get_square(cgame g, uint i, uint j) {
   if (g == NULL || i >= DEFAULT_SIZE || j >= DEFAULT_SIZE)
      abort();  // Gab changed i>DEFAULT_SIZE for i>=DEFAULT_SIZE same for j

   return g->tab[i][j];
}

int game_get_number(cgame g, uint i, uint j) {
   if (g == NULL || i >= DEFAULT_SIZE || j >= DEFAULT_SIZE) {
      abort();
   }

   square value = g->tab[i][j];

   if (value == S_EMPTY) {
      return -1;
   } else if (value == S_IMMUTABLE_ZERO || value == S_ZERO) {
      return 0;
   } else if (value == S_IMMUTABLE_ONE || value == S_ONE) {
      return 1;
   } else {
      abort();
   }
}

int game_get_next_square(cgame g, uint i, uint j, direction dir, uint dist) {
   if (g == NULL || i >= DEFAULT_SIZE || j >= DEFAULT_SIZE) {
      abort();
   }
   if (dist >= 3) {
      abort();
   }

   square value;

   if (dir == UP || dir == DOWN) {
      if (dir == UP) {
         dist = -dist;
      }
      if (i + dist >= DEFAULT_SIZE) {
         return -1;
      } else {
         value = g->tab[i + dist][j];
         return value;
      }
   } else if (dir == LEFT || dir == RIGHT) {
      if (dir == LEFT) {
         dist = -dist;
      }
      if (j + dist >= DEFAULT_SIZE) {
         return -1;
      } else {
         value = g->tab[i][j + dist];
         return value;
      }
   } else {
      abort();
   }
}

int game_get_next_number(cgame g, uint i, uint j, direction dir, uint dist) {
   if (g == NULL || i >= DEFAULT_SIZE || j >= DEFAULT_SIZE) {
      abort();
   }
   if (dist >= 3) {
      abort();
   }

   square value;
   if (dir == UP || dir == DOWN) {
      if (dir == UP) {
         dist = -dist;
      }
      if (i + dist >= DEFAULT_SIZE) {
         return -1;
      } else {
         value = g->tab[i + dist][j];
      }
   } else if (dir == LEFT || dir == RIGHT) {
      if (dir == LEFT) {
         dist = -dist;
      }
      if (j + dist >= DEFAULT_SIZE) {
         return -1;
      } else {
         value = g->tab[i][j + dist];
      }
   }

   if (value == S_EMPTY) {
      return -1;
   } else if (value == S_IMMUTABLE_ZERO || value == S_ZERO) {
      return 0;
   } else if (value == S_IMMUTABLE_ONE || value == S_ONE) {
      return 1;
   } else {
      abort();
   }
}

bool game_is_empty(cgame g, uint i, uint j) {
   if (g == NULL || i >= DEFAULT_SIZE || j >= DEFAULT_SIZE) {
      abort();
   }

   square value = g->tab[i][j];

   if (value == S_EMPTY) {
      return true;
   }
   return false;
}

bool game_is_immutable(cgame g, uint i, uint j) {
   if (g == NULL || i >= DEFAULT_SIZE || j >= DEFAULT_SIZE) {
      abort();
   }

   square value = g->tab[i][j];

   if (value == S_IMMUTABLE_ZERO || value == S_IMMUTABLE_ONE) {
      return true;
   }
   return false;
}

int game_has_error(cgame g, uint i, uint j) {
   if (g == NULL || i >= DEFAULT_SIZE || j >= DEFAULT_SIZE) {
      abort();
   }

   bool empty = game_is_empty(g, i, j);
   bool immutable = game_is_immutable(g, i, j);
   if (empty == true || immutable == true) {
      return 0;
   }

   int valueX = game_get_number(g, i, j);
   int valueY;
   int valueZ;
   direction dir;

   dir = UP;
   valueY = game_get_next_number(g, i, j, dir, 1);
   valueZ = game_get_next_number(g, i, j, dir, 2);

   if (valueX == valueY && valueX == valueZ && valueY == valueZ) {
      return -8000;
   }

   dir = DOWN;
   valueZ = game_get_next_number(g, i, j, dir, 1);

   if (valueX == valueY && valueX == valueZ && valueY == valueZ) {
      return -8000;
   }

   dir = DOWN;
   valueY = game_get_next_number(g, i, j, dir, 1);
   valueZ = game_get_next_number(g, i, j, dir, 2);

   if (valueX == valueY && valueX == valueZ && valueY == valueZ) {
      return -8000;
   }

   dir = LEFT;
   valueY = game_get_next_number(g, i, j, dir, 1);
   valueZ = game_get_next_number(g, i, j, dir, 2);

   if (valueX == valueY && valueX == valueZ && valueY == valueZ) {
      return -8000;
   }

   dir = RIGHT;
   valueZ = game_get_next_number(g, i, j, dir, 1);

   if (valueX == valueY && valueX == valueZ && valueY == valueZ) {
      return -8000;
   }

   dir = RIGHT;
   valueY = game_get_next_number(g, i, j, dir, 1);
   valueZ = game_get_next_number(g, i, j, dir, 2);

   if (valueX == valueY && valueX == valueZ && valueY == valueZ) {
      return -8000;
   }

   return 0;
}

bool game_check_move(cgame g, uint i, uint j, square s) {
   if (g == NULL) {
      abort();
   }
   square value = g->tab[i][j];

   if (value == S_IMMUTABLE_ZERO || value == S_IMMUTABLE_ONE || s == S_IMMUTABLE_ZERO || s == S_IMMUTABLE_ONE ||
       i >= DEFAULT_SIZE || j >= DEFAULT_SIZE) {
      return false;
   }
   return true;
}

void game_play_move(game g, uint i, uint j, square s) {
   if (g == NULL || i >= DEFAULT_SIZE ||
       j >= DEFAULT_SIZE) {  // ou >= ?  // Gab changed i>DEFAULT SIZE for i>=DEFAULT_SIZE, same for j
      exit(EXIT_FAILURE);
   }
   if (s != S_EMPTY && s != S_ONE && s != S_ZERO) {
      exit(EXIT_FAILURE);
   }
   g->tab[i][j] = s;
}

bool game_is_over(cgame g) {
   if (g == NULL) abort();
   int compt_h_zero = 0, compt_h_one = 0, compt_v_zero = 0, compt_v_one = 0;
   for (int i = 0; i < DEFAULT_SIZE; i++) {
      for (int j = 0; j < DEFAULT_SIZE; j++) {
         if (g->tab[i][j] == S_EMPTY) {
            return false;
         }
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
      }

      if (compt_h_one != compt_h_zero || compt_v_one != compt_v_zero) {
         return false;
      }
      compt_h_one = 0, compt_h_zero = 0, compt_v_one = 0, compt_v_zero = 0;
   }

   return true;
}

void game_restart(game g) {
   if (g == NULL) abort();
   for (int i = 0; i < DEFAULT_SIZE; i++) {
      for (int j = 0; j < DEFAULT_SIZE; j++) {
         if (g->tab[i][j] != S_IMMUTABLE_ONE && g->tab[i][j] != S_IMMUTABLE_ZERO) {
            g->tab[i][j] = S_EMPTY;
         }
      }
   }
}
