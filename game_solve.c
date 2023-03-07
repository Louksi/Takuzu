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

void usage(int argc, char* argv[])
{
  fprintf(stderr, "Usage: %s <option> <input> [<output>].\n", argv[0]);
  fprintf(stderr, "The first parameter <option> allows to choose the functionality of the program.\n");
  fprintf(stderr,
          "The second parameter <input> corresponds to the name of the input file containing the problem instance to be solved "
          "(in the specified format).\n");
  fprintf(
      stderr,
      "The third parameter <output> corresponds to the name of the output file containing the result of the program. This last "
      "parameter is optional, and if it is omitted, the program will simply display the result on the standard output.\n");

  exit(EXIT_FAILURE);
}

// Main loop
int main(int argc, char* argv[])
{
  if (argc < 3) {
    usage(argc, argv);
    return EXIT_FAILURE;
  }
  char* output;
  if (argc >= 4) {
    output = argv[3];
  }
  else {
    output = "stdout";
  }

  char* option = argv[1];
  char* input = argv[2];

  if (strcmp(option, "-s") == 0) {
    game g = game_load(input);
    bool b = game_solve(g);
    if (!b) {
      return EXIT_FAILURE;
    }
    game_save(g, output);
  }

  else if (strcmp(option, "-c") == 0) {
    game g = game_load(input);
    uint nb = game_nb_solutions(g);
    FILE* f = fopen(output, "w");
    if (f == NULL) {
      printf("Error");
      return 1;
    }
    fprintf(f, "%d\n", nb);
    fclose(f);
    return 0;
  }
}