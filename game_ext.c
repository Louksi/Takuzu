#include "game_ext.h"

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// #include "game.h"
#include "game_aux.h"
#include "game_struct.h"
#include "queue.h"

// ********** NEW EXTENDED **********

game game_new_ext(uint nb_rows, uint nb_cols, square* squares, bool wrapping,
                  bool unique)  // function the same as game_new, but add the ability to modify the parameters
{
  if (squares == NULL) abort();
  game newGame = (game)malloc(sizeof(struct game_s));
  if (newGame == NULL) abort();

  newGame->width = nb_cols;  // init all the params
  newGame->height = nb_rows;
  newGame->wrapping = wrapping;
  newGame->unique = unique;

  newGame->movments = queue_new();
  if (newGame->movments == NULL) abort();

  newGame->wasted = queue_new();
  if (newGame->wasted == NULL) abort();

  newGame->tab = (square**)malloc(newGame->height * sizeof(square*));  // dynamic allocation of the game rows
  if (newGame->tab == NULL) abort();

  for (int i = 0; i < newGame->height; i++) {
    newGame->tab[i] = (square*)calloc(newGame->width, sizeof(square));  // dynamic allocation of the game columns
    if (newGame->tab[i] == NULL) abort();
  }

  for (int i = 0; i < newGame->height; i++) {  // nested loop initialising the game grid
    for (int j = 0; j < newGame->width; j++) {
      square s = squares[i * newGame->width + j];  // i*newGame->width + j : conversion form an (x,y) position in the game grid
                                                   // to an index in the "squares" tab
      if (s < S_EMPTY || s > S_IMMUTABLE_ONE) abort();  // quick check to see if the square is valid
      newGame->tab[i][j] = s;
    }
  }

  return newGame;
}

// ********** NEW EMPTY EXTENDED **********

game game_new_empty_ext(uint nb_rows, uint nb_cols, bool wrapping,
                        bool unique)  // create an empty game, allowing you to chose some of the extended params
{
  game newGame = (game)malloc(sizeof(struct game_s));

  if (newGame == NULL) abort();

  newGame->width = nb_cols;  // init of all the parameters necessary to the good behaviour of the game structure
  newGame->height = nb_rows;
  newGame->wrapping = wrapping;
  newGame->unique = unique;
  newGame->movments = queue_new();
  newGame->wasted = queue_new();

  newGame->tab = (square**)malloc(newGame->height * sizeof(square*));  // dynamic allocation of the game rows
  if (newGame->tab == NULL) abort();

  for (int i = 0; i < newGame->height; i++) {
    newGame->tab[i] = (square*)malloc(newGame->width * sizeof(square));  // dynamic allowcation of the game cols
    if (newGame->tab[i] == NULL) abort();
  }
  for (int i = 0; i < newGame->height; i++) {
    for (int j = 0; j < newGame->width; j++) {
      newGame->tab[i][j] = S_EMPTY;  // filling the game with EMPTY squares
    }
  }

  return newGame;
}

// ********** NB ROWS **********

uint game_nb_rows(cgame g)
{
  if (g == NULL) abort();
  return g->height;
}

// ********** NB COLUMNS **********

uint game_nb_cols(cgame g)
{
  if (g == NULL) abort();
  return g->width;
}

// ********** IS WRAPPING **********

bool game_is_wrapping(cgame g)
{
  if (g == NULL) abort();
  return g->wrapping;
}

// ********** IS UNIQUE **********

bool game_is_unique(cgame g)
{
  if (g == NULL) abort();
  return g->unique;
}

// ********** UNDO **********

void game_undo(game g)
{
  if (g == NULL || g->movments == NULL || g->wasted == NULL) abort();
  if (!queue_is_empty(g->movments)) {              // if g->movments not empty (if it's empty, the function does nothing)
    move* m = (move*)queue_pop_tail(g->movments);  // get the last move played stored in g->movments
    assert(m);

    square s = game_get_square(g, m->i, m->j);  // get the current square

    g->tab[m->i][m->j] = m->squareBefore;  // put back the square that was there before

    m->squareBefore = s;  // store the current square

    queue_push_tail(g->wasted, m);  // put in g->wasted the move that was just undone
  }
}

// ********** REDO **********

void game_redo(game g)
{
  if (g == NULL || g->movments == NULL || g->wasted == NULL) abort();
  if (!queue_is_empty(g->wasted)) {              // if g->wasted not empty (if it's empty, the function does nothing)
    move* m = (move*)queue_pop_tail(g->wasted);  // get the last move played stored in g->wasted
    assert(m);

    square s = game_get_square(g, m->i, m->j);  // get the current square
    g->tab[m->i][m->j] = m->squareBefore;       // put back the square that was there before

    m->squareBefore = s;              // store the current square
    queue_push_tail(g->movments, m);  // put in g->movments the move that was just redone
  }
}

// ********** GET QUEUES **********

queue* game_movments(cgame g)
{
  if (g == NULL) abort();
  return g->movments;
}

queue* game_wasted(cgame g)
{
  if (g == NULL) abort();
  return g->wasted;
}