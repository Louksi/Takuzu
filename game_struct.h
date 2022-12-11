
// modifier struct
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"

struct game_s {
  uint Width;
  uint Height;
  bool wrapping;
  bool unique;
  square** tab;
  queue Movments;
  queue Wasted;
};
