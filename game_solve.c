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

void usage(char* argv[])
{
  fprintf(stderr, "Usage: %s <option> <input> [<output>].\n", argv[0]);
  fprintf(stderr,
          "<option>: -c -> count mode : the solver will ouput the number of solutions of your game\n"
          "          -s -> solve mode : the solver will output the first solution for your game\n");
  fprintf(stderr,
          "<input>: corresponds to the name of the input file containing the problem instance to be solved "
          "(in the specified format).\n");
  fprintf(stderr,
          "<output> [OPTIONAL]: corresponds to the name of the output file containing the result of the program. This last "
          "parameter is optional, and if it is omitted, the program will simply display the result on the standard output.\n");

  exit(EXIT_FAILURE);
}

// Main loop
int main(int argc, char* argv[])
{
  if (argc < 3) {
    usage(argv);
    return EXIT_FAILURE;
  }
  char* output;
  if (argc >= 4) {
    output = argv[3];
  }
  else {
    output = "none";
  }

  char* option = argv[1];
  char* input = argv[2];

  if (strcmp(option, "-s") == 0) {
    game g = game_load(input);
    bool b = game_solve(g);
    if (!b) {
      return EXIT_FAILURE;
    }
    if (strcmp(output, "none") == 0)
      game_print(g);
    else
      game_save(g, output);
  }

  else if (strcmp(option, "-c") == 0) {
    game g = game_load(input);
    uint nb = game_nb_solutions(g);

    if (strcmp(output, "none") != 0) {
      FILE* f = fopen(output, "w");
      if (f == NULL) {
        printf("Error");
        return 1;
      }
      fprintf(f, "%d\n", nb);
      fclose(f);
    }
    else
      printf("%d\n", nb);
    return 0;
  }
}