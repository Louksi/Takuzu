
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
    

    newGame->tab = (square**)calloc(nb_rows, sizeof(square*));
   
    for(int i = 0; i<nb_rows; i++) {
        newGame->tab[i] = (square*)calloc(nb_cols, sizeof(square)); 
    }
    for (int i = 0; i < nb_rows; i++) {
        for (int j = 0; j < nb_cols; j++) {
            square s = squares[i * size + j];
            if (s < S_EMPTY || s > S_IMMUTABLE_ONE) abort();
            newGame->tab[i][j] = s;  
        }
    }
  
  return newGame;
}


game game_new_empty_ext(uint nb_rows, uint nb_cols, bool wrapping, bool unique){

    game newGame = (game)calloc(1, sizeof(struct game_s));

    if (newGame == NULL) abort();
    
    newGame->width=nb_rows;
    newGame->height=nb_cols;
    newGame->wrapping=wrapping;
    newGame->unique=unique;
    

    newGame->tab = (square**)calloc(nb_rows, sizeof(square*));
   
    for(int i = 0; i<nb_rows; i++) {
        newGame->tab[i] = (square*)calloc(nb_cols, sizeof(square)); 
    }
    for (int i = 0; i < nb_rows; i++) {
        for (int j = 0; j < nb_cols; j++) {
            newGame->tab[i][j] = S_EMPTY;  
        }
    }
  
  return newGame;
}


uint game_nb_rows(cgame g){
    if (g == NULL) abort();
    return g->height;
}

uint game_nb_cols(cgame g){
    if (g == NULL) abort();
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