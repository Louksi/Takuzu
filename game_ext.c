
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_aux.h"
#include "game_struct.h"

// à ne pas laisser ici, mais je sais pas comment faire pour que ça marche
typedef struct move {
  uint i;
  uint j;
  square squareBefore;
  square squarePlayed;
} move;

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

uint game_nb_rows(cgame g)
{
  if (g == NULL) abort();
  return g->height;
}

uint game_nb_cols(cgame g)
{
  if (g == NULL) abort();
  return g->width;
}

bool game_is_wrapping(cgame g)
{
  if (g == NULL) abort();
  return g->wrapping;
}

bool game_is_unique(cgame g)
{
  if (g == NULL) abort();
  return g->unique;
}

void game_undo(game g)
{
  if (g == NULL || g->movments == NULL || g->wasted == NULL) abort();
  if (!queue_is_empty(g->movments)) {
    move* m = queue_pop_tail(g->movments);
    if (m == NULL) abort();
    queue_push_tail(g->wasted, m);
    g->tab[m->i][m->j] = m->squareBefore;
    // game_play_move(g, m->i, m->j, m->squareBefore);
  }
}

void game_redo(game g)
{
  if (g == NULL || g->movments == NULL || g->wasted == NULL) abort();
  if (!queue_is_empty(g->wasted)) {
    move* m = queue_pop_tail(g->wasted);
    if (m == NULL) abort();
    g->tab[m->i][m->j] = m->squarePlayed;
    // game_play_move(g, m->i, m->j, m->squarePlayed);
    queue_push_tail(g->movments, m);
  }
}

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