
//modifier struct
#include "game_aux.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"

struct game_s {
  uint Width;
  uint Height;
  bool wrapping;
  bool unique;
  square tab[DEFAULT_SIZE][DEFAULT_SIZE];
};