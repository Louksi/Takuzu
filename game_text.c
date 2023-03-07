#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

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

/*void game_solver(game g, int i, int j, game newGame, int* compteur)
{
  // game_print(newGame);
  // printf("hello%d %d\n", i, j);
  // if (i == game_nb_rows(g) && j == game_nb_cols(g)) {
  if (game_is_over(newGame)) {
    (*compteur)++;
    game_print(newGame);
    return;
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
}*/

// Main loop
int main(int argc, char* argv[])
{
  //|**********************************************************************|
  //|******** game definition section, feel free to change it :)   ********|
  //|******** just keep in mind that the g is called by "g" bellow ********|
  //|**********************************************************************|
  cgame g;
  if (argc > 1) {
    g = game_load(argv[1]);
  }
  else {
    g = game_new_empty_ext(4, 4, false, true);
    // game_set_square(g,0,0,S_IMMUTABLE_ZERO);
    /*game_set_square(g,0,0,S_IMMUTABLE_ZERO);
    game_set_square(g,0,1,S_IMMUTABLE_ZERO);
    game_set_square(g,0,3,S_IMMUTABLE_ZERO);*/
    // By default, the game is loaded with the default grid, seen as an exemple
  }

  bool b = game_solve(g);
  printf("solve %d\n", b);
  // game_print(g);
  // uint n = game_nb_solutions(g);

  // printf("compteur %d\n", n);
  char commandName;
  uint i, j;
  square toPlace;
  bool isCommandValid = false;
  char filename[256];
  // g = game_default();  // By default, the game is loaded with the default grid, seen as an exemple
  //************************** GAME'S CORE LOOP : ****************************

  while (!game_is_over(g)) {
    game_print(g);
    display_errors(g);

    printf("> ? [h for help]\n");
    scanf(" %c", &commandName);

    if (commandName == 'h')
      display_help();
    else if (commandName == 'r') {
      game_restart(g);
      printf("> action: restart\n");
    }
    else if (commandName == 'q') {
      printf("> action: quit\n");
      printf("> shame >:(\n");
      game_delete(g);
      return EXIT_SUCCESS;
    }
    else if (commandName == 'z') {
      game_undo(g);
      printf("> action: undo\n");
    }
    else if (commandName == 'y') {
      game_redo(g);
      printf("> action: redo\n");
    }
    else if (commandName == 's') {
      isCommandValid = true;
      if (isCommandValid) isCommandValid = (scanf("%s", filename) == 1);
      game_save(g, filename);
      printf("> action: saved\n");
    }
    else {
      if (commandName == 'w') {
        toPlace = S_ZERO;
        isCommandValid = true;
      }
      else if (commandName == 'b') {
        toPlace = S_ONE;
        isCommandValid = true;
      }
      else if (commandName == 'e') {
        toPlace = S_EMPTY;
        isCommandValid = true;
      }
      if (isCommandValid) isCommandValid = (scanf("%u %u", &i, &j) == 2);

      if (isCommandValid) {
        if (game_check_move(g, i, j, toPlace)) {
          game_play_move(g, i, j, toPlace);
          printf("> action: Play move \'%c\' into square (%u,%u)\n", commandName, i, j);
        }
        else
          printf("> Error: illegal move, try again :) [h for help]\n");
      }
      else
        printf("> Error: wrong command format, try again :) [h for help]\n");

      isCommandValid = false;
    }
  }

  game_print(g);
  printf("> Congratulation !\n");
  game_delete(g);
  return EXIT_SUCCESS;
}
char commandName;
uint i, j;
square toPlace;
bool isCommandValid = false;
char filename[256];