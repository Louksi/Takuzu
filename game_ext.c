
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


void game_undo(game g){
    //si on ajoute une pile moves à game_s
    if (g == NULL) abort();
    if (!queue_is_empty(g->moves)){
        ... move=queue_peek_tail(g->moves);
        queue_push_tail(g->redo,move)
    }
     //il faut ajouter à redo le coup qu'on vient d'enlever
    //jouer le coup (i,j) en mettant S_EMPTY à la place de ce qu'on vient de jouer
    //ne marche pas si on a écrasé une case (si on a rejoué sur une case déja jouée)
    //voir aussi qu'est ce qu'on stocke dans la pile : comment stocker un mouv ? : (i,j,square) ?
    queue_pop_tail(g->moves);


}

void game_redo(game g){
    if (g == NULL) abort();
    //il faut une 2e pile redo pour mémoriser la dernière séquence de coups annulés
    if (!queue_is_empty(g->redo)){
        ... move=queue_peek_tail(g->redo);
     queue_pop_tail(g->redo);
    }
    
}