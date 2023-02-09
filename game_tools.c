#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"

static square FindIndex(const char a[], int size, char value)
{
  square index = 0;

  while (index < size && a[index] != value) ++index;

  return (index == size ? -1 : index);
}

game game_load(char* filename)
{
  FILE* fileStream = fopen(filename, "r");
  if (fileStream == NULL) {
    exit(EXIT_FAILURE);
    fprintf(stderr, "this file do not exist");
  }
  int height, width, wrapping, unique;
  const char letterList[5] = { 'e', 'w', 'b', 'W', 'B' };

  fscanf(fileStream, "%d %d %d %d", &height, &width, &wrapping, &unique);
 
  game loadedGame = game_new_empty_ext(height, width, (bool)wrapping, (bool)unique);
  fgetc(fileStream);  // get rid of the \n
  for (int i = 0; i < height; i++) {
    for (int j = 0; j < width; j++) {
      if (!feof(fileStream)) {
        char c;
        fscanf(fileStream, "%c", &c);  // see for spaces???
        game_set_square(loadedGame, i, j, FindIndex(letterList, 5, c));
      }
    }
    fgetc(fileStream);  // get rid of the \n
  }
  /*
  // Gabbz lil comments, delete after reading :)
  // Dont' wanna pressure you during the Jam so I'm writing this shit here   > v <
  // I wrote my tests assuming you will upgrade this function so that the actual game is loaded instead of an empty
  // I know you did this in order that the function works even if you haven't completed it entierly yet.
  // Just want you to know that my test failing is NORMAL haha
  // Anyway, don't hesitate to ask for help if ya need. Have fun mate! :)
  */

  fclose(fileStream);
  return loadedGame;
}

void game_save(cgame g, char* filename)
{
  if (g == NULL || filename == NULL) {
    fprintf(stderr,
            "Error regarding at least one of the parameters in the function game_save() ofgame_tools.c\nUsage : "
            "game_save(param1, param2) where param 1 is a valid cgame and param2 is a filename.\n");
    exit(EXIT_FAILURE);
  }

// comment: file name takes one word, it cannot take a group of words separated by spaces like 'blabla bla bla' 
//          this results in an error. I'll try fixing it if you want
// - Gabz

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