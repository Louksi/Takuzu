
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

  game newGame = (game)calloc(1, sizeof(struct game_s));

  if (newGame == NULL) abort();

  newGame->width = nb_cols;
  newGame->height = nb_rows;
  newGame->wrapping = wrapping;
  newGame->unique = unique;

  newGame->tab = (square**)calloc(newGame->height, sizeof(square*));
  if (newGame->tab == NULL) abort();
  newGame->movments = queue_new();
  newGame->wasted = queue_new();

  for (int i = 0; i < newGame->width; i++) {
    newGame->tab[i] = (square*)calloc(nb_cols, sizeof(square));
    if (newGame->tab[i] == NULL) abort();
  }
  for (int i = 0; i < newGame->width; i++) {
    for (int j = 0; j < newGame->height; j++) {
      square s = squares[i * nb_rows + j];
      if (s < S_EMPTY || s > S_IMMUTABLE_ONE) abort();
      newGame->tab[i][j] = s;
    }
  }

  return newGame;
}

game game_new_empty_ext(uint nb_rows, uint nb_cols, bool wrapping, bool unique)
{
  game newGame = (game)calloc(1, sizeof(struct game_s));

  if (newGame == NULL) abort();

  newGame->width = nb_rows;
  newGame->height = nb_cols;
  newGame->wrapping = wrapping;
  newGame->unique = unique;

  newGame->tab = (square**)calloc(nb_rows, sizeof(square*));

  for (int i = 0; i < nb_rows; i++) {
    newGame->tab[i] = (square*)calloc(nb_cols, sizeof(square));
  }
  for (int i = 0; i < nb_rows; i++) {
    for (int j = 0; j < nb_cols; j++) {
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
  if (g == NULL) abort();
  if (!queue_is_empty(g->movments)) {
    move* m = queue_peek_tail(g->movments);
    queue_push_tail(g->wasted, m);
    queue_pop_tail(g->movments);
    game_play_move(g, m->i, m->j, m->squareBefore);
  }
}

void game_redo(game g)
{
  if (g == NULL) abort();
  if (!queue_is_empty(g->wasted)) {
    move* m = queue_peek_tail(g->wasted);
    game_play_move(g, m->i, m->j, m->squarePlayed);
    queue_push_tail(g->movments, m);
    queue_pop_tail(g->wasted);
  }
}