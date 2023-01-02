
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "queue.h"

// ********** GAME STRUCTURE **********

struct game_s {
  uint width;
  uint height;
  bool wrapping;
  bool unique;
  square** tab;
  queue* movments;
  queue* wasted;
};

// ********** MOVE STRUCTURE **********

typedef struct move {
  uint i;
  uint j;
  square squareBefore;
  square squarePlayed;
} move;
