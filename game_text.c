#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "game_ext.h"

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

// main loop
int main(void)
{
  char commandName;
  uint i, j;
  square toPlace;
  bool isCommandValid = false;
  square s[8] = { 1, 2, 1, 2, 1, 2, 1, 0 };
  game gtest = game_new_ext(2, 4, s, false, true);
  game g = game_new_ext(2, 4, s, false, true);
  // square squareArray[2 * 3] = { S_ONE, S_ZERO, S_ZERO, S_ZERO, S_ONE, S_ZERO };

  game_print(gtest);
  while (!game_is_over(g)) {
    game_print(g);
    /*printf("%d\n", game_get_next_square(g, 0, 0, UP, 1));
    printf("%d\n", game_get_next_square(g, 0, 0, LEFT, 1));
    printf("%d\n", game_get_next_square(g, 0, 7, UP, 1));
    printf("%d\n", game_get_next_square(g, 0, 7, RIGHT, 1));
    printf("%d\n", game_get_next_square(g, 3, 0, DOWN, 1));
    printf("%d\n", game_get_next_square(g, 3, 0, LEFT, 1));
    printf("%d\n", game_get_next_square(g, 3, 7, DOWN, 1));
    printf("%d\n", game_get_next_square(g, 3, 7, RIGHT, 1));*/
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