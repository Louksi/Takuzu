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

/*void game_solver(game g, int i, int j, game newGame){
  if (i==game_nb_rows(g) && j==game_nb_cols(g)){
    if (game_is_over(newGame)){
      game_print(newGame);
    }
  }
  if (!game_is_immutable(g, i, j)){
    game_set_square(newGame,i,j,S_ZERO);
    if ((i+1) < game_nb_rows(g)){
      game_solver(g,i+1,j,newGame);
    }
    if ((j+1) < game_nb_rows(g)){
      game_solver(g,i,j+1,newGame);
    }

    game_set_square(newGame,i,j,S_ONE);
    if ((i+1) < game_nb_rows(g)){
      game_solver(g,i+1,j,newGame);
    }
    if ((j+1) < game_nb_rows(g)){
      game_solver(g,i,j+1,newGame);
    }
  }
}*/

void game_solver(game* g, int i, int j, game* newGame, int* compteur, bool* stopSearch, bool allSolutions)
{
  if (game_is_over(*newGame)) {
    (*compteur)++;
    if (!allSolutions) { //case where we want only 1 sol
      *g = *newGame; //we update the game g with the solution stored in newGame
      *stopSearch = true; //we update the bool to stop the function
      return;
    }
    return;
  }
  else if (*stopSearch) { //case where we put the bool stopSearch at true to stop all recursive calls
    return;
  }
  else {
    if (i >= game_nb_rows(*g)) {
      game_solver(g, 0, j + 1, game_copy(newGame), compteur, stopSearch, allSolutions);  // gets to the start of the next line
    }

    // if j >=nb_cols, we stop the program (we reached the end of the grid and the game is not a solution)
    else if (j >= game_nb_cols(*g)) {
      return;
    }

    else if (game_is_immutable(*g, i, j)) {
      game_solver(g, i + 1, j, game_copy(newGame), compteur, stopSearch, allSolutions);  // if immutable go to the next square
    }

    else {
      // sets the square to zero
      game_set_square(*newGame, i, j, S_ZERO);
      game_solver(g, i + 1, j, game_copy(newGame), compteur, stopSearch, allSolutions);

      // sets the square to one
      game_set_square(*newGame, i, j, S_ONE);
      game_solver(g, i + 1, j, game_copy(newGame), compteur, stopSearch, allSolutions);
    }
  }
}

bool game_solve(game g)
{
  game new = game_copy(g);
  int compteur = 0;
  bool stopSearch = false;
  game_solver(&g, 0, 0, &new, &compteur, &stopSearch, false);
  printf("solution: \n");
  game_print(g);
  printf("ended solution\n");
  if (game_is_over(g)) {  // if no sol, g unchanged
    return true;
  }
  return false;
}

uint game_nb_solutions(cgame g)
{
  game new = game_copy(g);
  int compteur = 0;
  bool stopSearch = false;
  game_solver(&new, 0, 0, &new, &compteur, &stopSearch, true);
  return compteur;
}
