#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"

#define ERROR_CODE -8000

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

  if (fscanf(fileStream, "%d %d %d %d", &height, &width, &wrapping, &unique) != 4) exit(EXIT_FAILURE);

  game loadedGame = game_new_empty_ext(height, width, (bool)wrapping, (bool)unique);
  fgetc(fileStream);  // get rid of the \n
  for (int i = 0; i < height; i++) {
    for (int j = 0; j < width; j++) {
      if (!feof(fileStream)) {
        char c;
        if (fscanf(fileStream, "%c", &c) != 1) exit(EXIT_FAILURE);
        game_set_square(loadedGame, i, j, FindIndex(letterList, 5, c));
      }
    }
    fgetc(fileStream);  // get rid of the \n
  }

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

  FILE* fileStream = fopen(filename, "w");
  if (fileStream == NULL) exit(EXIT_FAILURE);
  char squareToAscii[5] = { 'e', 'w', 'b', 'W', 'B' };
  int wrapping = (int)g->wrapping;
  int unique = (int)g->unique;
  fprintf(fileStream, "%d %d %d %d\n", g->height, g->width, wrapping, unique);
  for (int i = 0; i < g->height; i++) {
    for (int j = 0; j < g->width; j++) {
      fprintf(fileStream, "%c", squareToAscii[game_get_square(g, i, j)]);
    }
    fprintf(fileStream, "\n");
  }
  fclose(fileStream);
}

void game_solver(game g, int i, int j, game newGame, int* compteur, bool* stopSearch, bool allSolutions)
{
  if (*stopSearch) {  // stops the function if we want to return one unique solution
    return;
  }

  if (j >= game_nb_cols(g)) {     // this runs only when the game has been gone through
    if (game_is_over(newGame)) {  // if the game we computed is a solution, we want to save it and/or increment the count
      (*compteur)++;
      if (!allSolutions) {  // case where we want only 1 sol
        for (int k = 0; k < newGame->height; k++) {
          for (int l = 0; l < newGame->width; l++) {
            g->tab[k][l] = newGame->tab[k][l];
          }
        }
        g = newGame;         // we update the game g with the solution stored in newGame
        *stopSearch = true;  // we update the bool to stop the function
        return;
      }
      return;
    }
    return;
  }

  else if (i >= game_nb_rows(g)) {                                          // when we are at the bottom of a column
    game_solver(g, 0, j + 1, newGame, compteur, stopSearch, allSolutions);  // gets to the start of the next line
  }

  else if (game_is_immutable(g, i, j)) {
    game_solver(g, i + 1, j, newGame, compteur, stopSearch, allSolutions);  // if immutable go to the next square
  }

  else {
    game_set_square(newGame, i, j, S_ZERO);  // sets a white to (i,j)

    if (game_has_error(newGame, i, j) == 0) game_solver(g, i + 1, j, newGame, compteur, stopSearch, allSolutions);

    game_set_square(newGame, i, j, S_ONE);  // sets a white to (i,j)

    if (game_has_error(newGame, i, j) == 0) game_solver(g, i + 1, j, newGame, compteur, stopSearch, allSolutions);

    game_set_square(newGame, i, j, S_EMPTY);  // sets an empty to (i,j)
  }
}

bool game_solve(game g)
{
  game new = game_copy(g);
  int compteur = 0;
  bool stopSearch = false;
  game_solver(g, 0, 0, new, &compteur, &stopSearch, false);
  game_delete(new);
  if (game_is_over(g)) {  // if no sol, g unchanged
    return true;
  }
  return false;
}

////////

game game_random()
{
  // rdm nb rows and cols
  // formula: number = (rand() % (upper - lower + 1)) + lower
  int rows;  // get an even nb between 1 and 10 (included)   in the range [m,n], use ((m/2) + rand() % ((n-m+2)/2))*2
  int cols;

  // rdm nb to determine Wrapping and/or Unique
  bool wrapping;
  bool unique;
  int wrap;
  int uniq;

  bool solvable = false;
  game grdm;

  while (!solvable) {
    rows = ((2 / 2) + rand() % ((10 - 2 + 2) / 2)) *
           2;  // get an even nb between 1 and 10 (included)   in the range [m,n], use ((m/2) + rand() % ((n-m+2)/2))*2
    printf("rows = %d\n", rows);
    cols = ((2 / 2) + rand() % ((10 - 2 + 2) / 2)) * 2;
    printf("cols = %d\n", cols);

    // rdm nb to determine Wrapping and/or Unique
    wrapping = false;
    unique = false;
    wrap = (rand() % (12 - 0 + 1));
    uniq = (rand() % (12 - 0 + 1));
    if (wrap == 6) {
      wrapping = true;
    }
    if (uniq == 11) {
      unique = true;
    }

    // create empty game with random computed parameters
    grdm = game_new_empty_ext(rows, cols, wrapping, unique);
    printf("\n empty:");
    game_print(grdm);
    solvable = game_solve(grdm);
  }
  printf("\n solution:");
  game_print(grdm);

  // get the random positions for the immutable squares
  int nbmax = (rows * cols) / 4;
  if (nbmax == 0) {
    nbmax = 1;
  }
  for (int i = 0; i < nbmax; i++) {
    int rdmR = (rand() % (rows)) + 0;
    int rdmC = (rand() % (cols)) + 0;
    printf("%d %d\n", rdmR, rdmC);
    // set rdm positions at IMMUTABLE
    square s = game_get_square(grdm, rdmR, rdmC);
    printf("square %d\n", s);
    if (s == S_ONE) {
      printf("ici\n");
      game_set_square(grdm, rdmR, rdmC, S_IMMUTABLE_ONE);
    }
    else if (s == S_ZERO) {
      printf("non ici\n");
      game_set_square(grdm, rdmR, rdmC, S_IMMUTABLE_ZERO);
    }
    else {
      game_set_square(grdm, rdmR, rdmC, S_EMPTY);
    }
    printf("square get %d\n", game_get_square(grdm, rdmR, rdmC));
  }

  game_print(grdm);
  // then restart game so that all others are EMPTY
  game_restart(grdm);

  printf("\n random game computed:");
  game_print(grdm);

  return grdm;
}

//////

uint game_nb_solutions(cgame g)
{
  game new = game_copy(g);
  int compteur = 0;
  bool stopSearch = false;
  game_solver(new, 0, 0, new, &compteur, &stopSearch, true);
  game_delete(new);

  printf("\nhere is a random game\n");

  return compteur;
}
