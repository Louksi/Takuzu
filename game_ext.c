
#include "game_struct.h"
#include "game_aux.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"

game game_new_ext(uint nb_rows, uint nb_cols, square* squares, bool wrapping, bool unique){
    
    if (squares == NULL) abort();

    game newGame = (game)calloc(1, sizeof(struct game_s));

    if (newGame == NULL) abort();
    newGame->width=nb_rows;
    newGame->height=nb_cols;
    newGame->wrapping=wrapping;
    newGame->unique=unique;
    int size = DEFAULT_SIZE;
    newGame->tab = (square**)calloc(size, sizeof(square*));

    for(int i = 0; i<size; i++) {
        newGame->tab[i] = (square*)calloc(size, sizeof(square)); 
    }
    for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      square s = squares[i * size + j];
      if (s < S_EMPTY || s > S_IMMUTABLE_ONE) abort();
      newGame->tab[i][j] = s;  // modified j*size + i en i*size+i
    }
  }

  return newGame;
}


game game_new_empty_ext(uint nb_rows, uint nb_cols, bool wrapping, bool unique);


uint game_nb_rows(cgame g){
    return g->height;
}

uint game_nb_cols(cgame g){
    return g->width;
}


bool game_is_wrapping(cgame g){
    if (g == NULL) abort();
    return g->wrapping;
}


bool game_is_unique(cgame g){
    if (g == NULL) abort();
    return g->unique;
}


void game_undo(game g);

void game_redo(game g);