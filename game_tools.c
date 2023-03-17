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

void game_solver(game g, int i, int j, game newGame, int* compteur, bool* stopSearch, bool allSolutions){
  if (*stopSearch){
    printf("stopsearch\n");
    return;
  }

  if (j >= game_nb_cols(g)){
    printf("we are at the end of the ame (full rows and columns)\n");
    if (game_is_over(newGame)){
      printf("the game is over! we have a solution!! \n");
      (*compteur)++;
      printf("---\n solution nb: %i \n", *compteur);
      game_print(newGame);
      if (!allSolutions) {  // case where we want only 1 sol
        for (int k = 0; k < newGame->height; k++) {
          for (int l = 0; l < newGame->width; l++) {
            g->tab[k][l] = newGame->tab[k][l];
          }
        }
        g = newGame;  // we update the game g with the solution stored in newGame
        *stopSearch = true;  // we update the bool to stop the function
        return;
      }
      return;
    }
    printf("the game is not over however, sorry\n");
    return;
  }

  else if (i >= game_nb_rows(g)) {
    printf("increment j because we have done the full column\n");
    game_solver(g, 0, j + 1, newGame, compteur, stopSearch, allSolutions);  // gets to the start of the next line
  }

  else if (game_is_immutable(g, i, j)) {
    printf("this is an immutable square, we should not do anything there\n");
    game_solver(g, i + 1, j, newGame, compteur, stopSearch, allSolutions);  // if immutable go to the next square
  }

  else{
    game_set_square(newGame, i, j, S_ZERO); // sets a white to (i,j)
    game_solver(g, i + 1, j, newGame, compteur, stopSearch, allSolutions);

    game_set_square(newGame, i, j, S_ONE); // sets a white to (i,j)
    game_solver(g, i + 1, j, newGame, compteur, stopSearch, allSolutions);

    return;
  }

}

// void game_solver(game g, int i, int j, game newGame, int* compteur, bool* stopSearch, bool allSolutions)
// {
//   if (*stopSearch) {  // case where we put the bool stopSearch at true to stop all recursive calls
//     return;
//   }
//   else if (game_is_over(newGame)) {
//     (*compteur)++;
//     printf("---\n solution nb: %i \n", *compteur);
//     game_print(newGame);
//     if (!allSolutions) {  // case where we want only 1 sol
//       for (int k = 0; k < newGame->height; k++) {
//         for (int l = 0; l < newGame->width; l++) {
//           g->tab[k][l] = newGame->tab[k][l];
//         }
//       }
//       g = newGame;  // we update the game g with the solution stored in newGame
//       *stopSearch = true;  // we update the bool to stop the function
//       return;
//     }
//     return;
//   }

//   else {
//     if (i >= game_nb_rows(g)) {
//       game_solver(g, 0, j + 1, newGame, compteur, stopSearch, allSolutions);  // gets to the start of the next line
//     }

//     // if j >=nb_cols, we stop the program (we reached the end of the grid and the game is not a solution)
//     else if (j >= game_nb_cols(g)) {
//       return;
//     }

//     else if (game_is_immutable(g, i, j)) {
//       game_solver(g, i + 1, j, newGame, compteur, stopSearch, allSolutions);  // if immutable go to the next square
//     }

//     else {

//       printf("--------------------\n current sol:\n");
//       game_print(newGame);

//       game_set_square(newGame, i, j, S_ZERO);

//       printf("test white on i: %d, j: %d\n", i, j);
//       game_print(newGame);
//       if (game_has_error(newGame, i, j) != ERROR_CODE){
//         game_solver(g, i + 1, j, newGame, compteur, stopSearch, allSolutions);
//       }

//       game_set_square(newGame, i, j, S_ONE);

//       printf("test black on i: %d, j: %d\n", i, j);
//       game_print(newGame);
//       if (game_has_error(newGame, i, j) != ERROR_CODE){
//         game_solver(g, i + 1, j, newGame, compteur, stopSearch, allSolutions);
//       }


//       printf("end of solution with this game\n");
//       game_print(newGame);
//       return;
//     }
//   }
// }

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

uint game_nb_solutions(cgame g)
{
  game new = game_copy(g);
  int compteur = 0;
  bool stopSearch = false;
  game_solver(new, 0, 0, new, &compteur, &stopSearch, true);
  game_delete(new);
  return compteur;
}







// void game_solver(game g, int i, int j, game newGame, int* compteur, bool* stopSearch, bool allSolutions)
// {
//   /*if (i > 0) {
//     if (game_has_error(newGame, i - 1, j)) {
//       return;
//     }
//   }*/
//   // game_print(newGame);
//   if (*stopSearch) {  // case where we put the bool stopSearch at true to stop all recursive calls
//     return;
//   }
//   else if (game_is_over(newGame)) {
//     // printf("%d %d\n", i, j);
//     (*compteur)++;
//     if (!allSolutions) {  // case where we want only 1 sol
//       for (int k = 0; k < newGame->height; k++) {
//         for (int l = 0; l < newGame->width; l++) {
//           g->tab[k][l] = newGame->tab[k][l];
//         }
//       }
//       // g = newGame;  // we update the game g with the solution stored in newGame
//       *stopSearch = true;  // we update the bool to stop the function
//       return;
//     }
//     return;
//   }
//   else {
//     if (i >= game_nb_rows(g)) {
//       // printf("hi1\n");
//       game_solver(g, 0, j + 1, newGame, compteur, stopSearch, allSolutions);  // gets to the start of the next line
//     }

//     // if j >=nb_cols, we stop the program (we reached the end of the grid and the game is not a solution)
//     else if (j >= game_nb_cols(g)) {
//       // printf("hi2\n");
//       return;
//     }

//     else if (game_is_immutable(g, i, j)) {
//       // printf("hi3\n");
//       game_solver(g, i + 1, j, newGame, compteur, stopSearch, allSolutions);  // if immutable go to the next square
//     }

//     else {
//       // sets the square to zero
//       game_set_square(newGame, i, j, S_ZERO);
//       /*if (game_has_error(newGame, i, j) !=
//           ERROR_CODE)  // if the move that has just been played is illegal, skip to the other one
//       {
//         printf("----- checked white----\n");
//         game_print(newGame);
//         printf("-----------------------\n");
//         game_solver(g, i + 1, j, newGame, compteur, stopSearch, allSolutions);
//       }*/
//       game_solver(g, i + 1, j, newGame, compteur, stopSearch, allSolutions);

//       // sets the square to one

//       game_set_square(newGame, i, j, S_ONE);
//       /*if (game_has_error(newGame, i, j) != ERROR_CODE) {
//         printf("----- checked black ----\n");
//         game_print(newGame);
//         printf("------------------------\n");
//         game_solver(g, i + 1, j, newGame, compteur, stopSearch, allSolutions);
//       }*/
//       game_solver(g, i + 1, j, newGame, compteur, stopSearch, allSolutions);
//       // game_print(newGame);
//       // printf("hi4\n");
//       return;
//     }
//   }
// }



