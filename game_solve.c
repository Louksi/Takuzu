#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_tools.h"

// I/O functions:

void display_errors(cgame g)
{
  for (uint i = 0; i < game_nb_rows(g); i++) {
    for (uint j = 0; j < game_nb_cols(g); j++) {
      if (game_has_error(g, i, j)) printf("Error at Square (%u,%u)\n", i, j);
    }
  }
}

void display_help(void)
{
  printf("> action: help\n");
  printf("- press \'w <i> <j>\' to put a zero/white at square (i,j)\n");
  printf("- press \'b <i> <j>\' to put a one/black at square (i,j)\n");
  printf("- press \'e <i> <j>\' to empty square (i,j)\n");
  printf("- press \'z\' to undo\n");
  printf("- press \'y\' to redo\n");
  printf("- press \'r\' to restart\n");
  printf("- press \'q\' to quit\n");
}

/*void game_solver(game g, int i, int j, game newGame, int * compteur)
{
  // game_print(newGame);
  // printf("hello%d %d\n", i, j);
  // if (i == game_nb_rows(g) && j == game_nb_cols(g)) {
  if (game_is_over(newGame)) {
    (*compteur)++;
    game_print(newGame);
    game_save(g,"solution");
    return EXIT_SUCCESS;
    //return;
  }
  //}
  else {
    if (i >= game_nb_rows(g)) {
      game_solver(g, 0, j + 1, game_copy(newGame), compteur);  // gets to the start of the next line
    }

    // if j >=nb_cols, we stop the program (we reached the end of the grid and the game is not a solution)
    else if (j >= game_nb_cols(g)) {
      return;
    }

    else if (game_is_immutable(g, i, j)) {
      game_solver(g, i + 1, j, game_copy(newGame), compteur);  // if immutable go to the next square
    }

    else {
      // sets the square to zero
      game_set_square(newGame, i, j, S_ZERO);
      game_solver(g, i + 1, j, game_copy(newGame), compteur);

      // sets the square to one
      game_set_square(newGame, i, j, S_ONE);
      game_solver(g, i + 1, j, game_copy(newGame), compteur);
    }
  }
}
*/
// Main loop
int main(int argc, char* argv[])
{
  //|**********************************************************************|
  //|******** game definition section, feel free to change it :)   ********|
  //|******** just keep in mind that the g is called by "g" bellow ********|
  //|**********************************************************************|
  game g;
  if (argc < 3) {
    return EXIT_FAILURE;
  }
  if (argc >= 4) {
    char* option = argv[2];
    char* input = argv[3];
    char* output = argv[4];
  }

  char* option = argv[2];
  char* input = argv[3];
  // char* output = "stdout";

  if (strcmp(option, "-s")) {
    game g = game_load(input);
    bool b = game_solve(g);
    game_save(g, output);
    // je pense qu'il y a un pb entre pointeur et pas pointeur, je sais pas si g est modifié ou pas
    // faire le cas sur stdout
  }
  else if (strcmp(option, "-c")) {
    game g = game_load(input);
    uint nb = game_nb_solutions(g);
    FILE* f = fopen(input, "w");
    if (f == NULL) {
      printf("Error");
      return 1;
    }
    fprintf(f, "%d", nb);

    fclose(f);
    return 0;
  }
}