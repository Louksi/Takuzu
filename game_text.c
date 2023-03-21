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
  printf("- press \'s <filename>\' to save the game into a file\n");
  printf("- press \'q\' to quit\n");
}

// Main loop
int main(int argc, char* argv[])
{
  //|**********************************************************************|
  //|******** game definition section, feel free to change it :)   ********|
  //|******** just keep in mind that the g is called by "g" bellow ********|
  //|**********************************************************************|
  game g;
  if (argc > 1) {
    g = game_load(argv[1]);
  }
  else {
    square array[16] = { S_ZERO,  S_ONE,   S_ZERO, S_EMPTY, S_EMPTY, S_ONE,   S_ONE, S_EMPTY,
                         S_EMPTY, S_EMPTY, S_ZERO, S_EMPTY, S_EMPTY, S_EMPTY, S_ONE, S_EMPTY };
    g = game_new_ext(4, 4, array, true, true);
    // By default, the game is loaded with the default grid, seen as an exemple
  }
  /*game_print(g);
  game_solve(g);
  game_print(g);

  game_print(gtestext1);
  game_solve(gtestext1);
  game_print(gtestext1);*/
  char commandName;
  uint i, j;

  bool isCommandValid = false;
  char filename[256];
  // g = game_default();  // By default, the game is loaded with the default grid, seen as an exemple
  //************************** GAME'S CORE LOOP : ****************************

  while (!game_is_over(g)) {
    game_print(g);
    display_errors(g);

    printf("> ? [h for help]\n");
    if (scanf(" %c", &commandName) != 1) exit(EXIT_FAILURE);
    ;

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
      // square toPlace;
      square toPlace = S_EMPTY;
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