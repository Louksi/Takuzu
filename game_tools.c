#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_struct.h"

game game_load(char* filename);

void game_save(cgame g, char* filename)
{
  if (g == NULL || filename == NULL) {
    fprintf(stderr,
            "Error regarding at least one of the parameters in the function game_save() ofgame_tools.c\nUsage : "
            "game_save(param1, param2) where param 1 is a valid cgame and param2 is a filename.\n");
    exit(EXIT_FAILURE);
  }

  FILE* fileStream = fopen(filename, "w");
  if (fileStream == NULL) exit(EXIT_FAILURE);
  char squareToAscii[5] = { 'e', 'w', 'b', 'W', 'B' };
  int wrapping = (int)g->wrapping;
  int unique = (int)g->unique;
  fprintf(fileStream, "%d %d %d %d\n", g->width, g->height, wrapping, unique);
  for (int i = 0; i < g->width; i++) {
    for (int j = 0; j < g->height; j++) {
      fprintf(fileStream, "%c", squareToAscii[game_get_square(g, i, j)]);
    }
    fprintf(fileStream, "\n");
  }
  fclose(fileStream);
}