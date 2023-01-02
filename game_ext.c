#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "game_struct.h"

// ********** CHANGE COORDINATES **********

uint* changecoords2(int height, int width, int i, int j)
{
  while (i >= height || j >= width) {
    if (i >= height) {
      i = abs(i - (height - 1)) - 1;
    }
    if (j >= width) {
      j = abs(j - (width - 1)) - 1;
    }
  }

  while (i < 0 || j < 0) {
    if (i < 0) {
      i = abs((height + i));
    }
    if (j < 0) {
      j = abs((width + j));
    }
  }
  uint* tup = (uint*)malloc(2 * sizeof(uint));
  tup[0] = i;
  tup[1] = j;
  return tup;
}

// ********** NEW EXTENDED **********

game game_new_ext(uint nb_rows, uint nb_cols, square* squares, bool wrapping, bool unique)
{
  if (squares == NULL) abort();
  game newGame = (game)malloc(sizeof(struct game_s));
  if (newGame == NULL) abort();

  newGame->width = nb_cols;
  newGame->height = nb_rows;
  newGame->wrapping = wrapping;
  newGame->unique = unique;

  newGame->movments = queue_new();
  if (newGame->movments == NULL) abort();

  newGame->wasted = queue_new();
  if (newGame->wasted == NULL) abort();

  newGame->tab = (square**)malloc(newGame->height * sizeof(square*));
  if (newGame->tab == NULL) abort();

  for (int i = 0; i < newGame->height; i++) {
    newGame->tab[i] = (square*)calloc(newGame->width, sizeof(square));
    if (newGame->tab[i] == NULL) abort();
  }

  for (int i = 0; i < newGame->height; i++) {
    for (int j = 0; j < newGame->width; j++) {
      square s = squares[i * newGame->width + j];
      if (s < S_EMPTY || s > S_IMMUTABLE_ONE) abort();
      newGame->tab[i][j] = s;
    }
  }

  return newGame;
}

// ********** NEW EMPTY EXTENDED **********

game game_new_empty_ext(uint nb_rows, uint nb_cols, bool wrapping, bool unique)
{
  game newGame = (game)malloc(sizeof(struct game_s));

  if (newGame == NULL) abort();

  newGame->width = nb_cols;
  newGame->height = nb_rows;
  newGame->wrapping = wrapping;
  newGame->unique = unique;
  newGame->movments = queue_new();
  newGame->wasted = queue_new();

  newGame->tab = (square**)malloc(newGame->height * sizeof(square*));
  if (newGame->tab == NULL) abort();

  for (int i = 0; i < newGame->height; i++) {
    newGame->tab[i] = (square*)malloc(newGame->width * sizeof(square));
    if (newGame->tab[i] == NULL) abort();
  }
  for (int i = 0; i < newGame->height; i++) {
    for (int j = 0; j < newGame->width; j++) {
      newGame->tab[i][j] = S_EMPTY;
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
  if (!queue_is_empty(g->movments)) {
    move* m = (move*)queue_pop_tail(g->movments);
    if (m == NULL) abort();

    square s = game_get_square(g, m->i, m->j);

    g->tab[m->i][m->j] = m->squarePlayed;

    char color;
    if (data->squarePlayed == 0) color = 'e';
    if (data->squarePlayed == 1) color = 'w';
    if (data->squarePlayed == 2) color = 'b';

    printf("> action: play move '%c' into square (%d,%d)\n", color, m->i, m->j);

    m->squareBefore = s;
    queue_push_tail(g->wasted, m);
  }
}

// ********** REDO **********

void game_redo(game g)
{
  if (g == NULL || g->movments == NULL || g->wasted == NULL) abort();
  if (!queue_is_empty(g->wasted)) {
    move* m = (move*)queue_pop_tail(g->wasted);
    if (m == NULL) abort();
    square s = game_get_square(g, m->i, m->j);
    g->tab[m->i][m->j] = m->squarePlayed;

    char color;
    if (data->squarePlayed == 0) color = 'e';
    if (data->squarePlayed == 1) color = 'w';
    if (data->squarePlayed == 2) color = 'b';

    printf("> action: play move '%c' into square (%d,%d)\n", color, m->i, m->j);

    m->squareBefore = s;
    queue_push_tail(g->movments, m);
  }
}

// ********** CREATE QUEUES **********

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