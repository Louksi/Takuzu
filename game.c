#include "game.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game_aux.h"
#include "game_ext.h"
#include "game_struct.h"

#define ERROR_CODE -8000
#define MAXSIZE 10

void checkparams(cgame g, uint i, uint j)
{
  if (g->wrapping == false) {
    if (g == NULL || i > g->height || j > g->width) abort();
  }
}

uint* changecoords(uint height, uint width, uint i, uint j)
{
  while (i >= height || j >= width) {
    if (i >= height) {
      i = abs(i - (height - 1));
    }
    if (j >= width) {
      j = abs(j - (width - 1));
    }
  }
  uint* tup = (uint*)malloc(2 * sizeof(uint));
  tup[0] = i;
  tup[1] = j;
  return tup;
}
// à changer si vous trouvez mieux, pour l'instant j'ai réécrit mes fonctions avec ça
// si on peut changer ça en addresses mémoires pour changer directement les coordonnées
//   ça serait mieux: void function + pas de pb avec 2 valeurs à renvoyer
// je retourne un tuple, c'est pas l'idéal je sais
//    du coup à chaque appel de changecoords, oubliez pas de
//       * récupérer le tuple dans une variable : uint tup= changecoords ...
//       * associer à votre i sa nouvelle valeur : tup(0)
//       * idem pour j

typedef struct move {
  uint i;
  uint j;
  square squareBefore;
  square squarePlayed;
} move;

void checkPtr(void* ptr)
{
  if (ptr == NULL) {
    fprintf(stderr, "not enough memory and/or bad argument");
    abort();
  }
}

game game_new(square* squares)
{
  checkPtr(squares);

  game newGame = (game)calloc(1, sizeof(struct game_s));

  checkPtr(newGame);
  int size = DEFAULT_SIZE;
  newGame->height = size;
  newGame->width = size;
  newGame->wrapping = false;
  newGame->unique = false;
  newGame->wasted = queue_new();
  newGame->movments = queue_new();

  newGame->tab = (square**)calloc(size, sizeof(square*));

  checkPtr(newGame->tab);
  for (int i = 0; i < size; i++) {
    newGame->tab[i] = (square*)calloc(size, sizeof(square));
    checkPtr(newGame->tab[i]);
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

game game_new_empty(void)
{
  square squareArray[DEFAULT_SIZE * DEFAULT_SIZE] = { S_EMPTY };
  game newGame = game_new(squareArray);

  //  if (newGame == NULL) abort();
  //  for (int i = 0; i < newGame->width; i++) {
  //    for (int j = 0; j < newGame->height; j++) {
  //      newGame->tab[i][j] = S_EMPTY;
  //    }
  //  }

  printf("passed new_empty\n");
  return newGame;
}

game game_copy(cgame g)
{
  checkPtr((game)g);
  square squareArray[DEFAULT_SIZE * DEFAULT_SIZE] = { S_EMPTY };
  game copy = game_new_ext(g->width, g->height, squareArray, g->wrapping, g->unique);

  checkPtr(copy);

  for (int i = 0; i < copy->width; i++) {
    for (int j = 0; j < copy->height; j++) {
      copy->tab[i][j] = g->tab[i][j];
    }
  }

  return copy;
}

bool game_equal(cgame g1, cgame g2)
{
  if (g1 == NULL || g2 == NULL) abort();

  if (g1->height != g2->height || g1->width != g2->width) return false;

  for (int i = 0; i < g1->width;
       i++) {  // might have to inverse width and height later in case I made an oopsy and it doesn't work
    for (int j = 0; j < g1->height; j++) {
      if (g1->tab[i][j] != g2->tab[i][j]) return false;
    }
  }

  return true;
}

void game_delete(game g)
{
  if (g == NULL) return;

  if (g->tab != NULL) {
    for (int i = 0; i < g->width; i++) {
      if (g->tab[i] != NULL) {
        free(g->tab[i]);
      }
    }
    free(g->tab);
  }
  queue_free(g->movments);
  queue_free(g->wasted);
  free(g);
}

void game_set_square(game g, uint i, uint j, square s)
{
  checkparams(g, i, j);
  if (s < S_EMPTY || s > S_IMMUTABLE_ONE) abort();

  g->tab[i][j] = s;
}

square game_get_square(cgame g, uint i, uint j)
{
  checkparams(g, i, j);
  return g->tab[i][j];
}

int game_get_number(cgame g, uint i, uint j)
{
  checkparams(g, i, j);

  if (g->wrapping == true && (i >= g->height || j >= g->width)) {
    uint* tup = changecoords(g->height, g->width, i, j);
    i = tup[0];
    j = tup[1];
    free(tup);
  }

  square value = g->tab[i][j];

  if (value == S_EMPTY) {
    return -1;
  }
  else if (value == S_IMMUTABLE_ZERO || value == S_ZERO) {
    return 0;
  }
  else if (value == S_IMMUTABLE_ONE || value == S_ONE) {
    return 1;
  }
  else {
    abort();
  }
}

int game_get_next_square(cgame g, uint i, uint j, direction dir, uint dist)
{
  checkparams(g, i, j);
  if (dist >= 3) {
    abort();
  }

  int ival[] = { i - dist, i + dist, i + 0, i + 0 };
  int jval[] = { j + 0, j + 0, j - dist, j + dist };
  if (ival[dir] >= (g->height - 1) || jval[dir] >= (g->width - 1)) {
    if (g->wrapping == false) {
      return -1;
    }
    else {
      uint* tup = changecoords(g->height, g->width, ival[dir], jval[dir]);
      ival[dir] = tup[0];
      jval[dir] = tup[1];
      free(tup);
    }
  }
  return g->tab[ival[dir]][jval[dir]];
  /*
    if (dir == UP || dir == DOWN)
    {
      if (dir == UP) {
        dist = -dist;
      }
      if (i + dist >= DEFAULT_SIZE) {
        return -1;
      }
      else {
        value = g->tab[i + dist][j];
        return value;
      }
    }
    else if (dir == LEFT || dir == RIGHT)
    {
      if (dir == LEFT) {
        dist = -dist;
      }
      if (j + dist >= DEFAULT_SIZE) {
        return -1;
      }
      else {
        value = g->tab[i][j + dist];
        return value;
      }
    }
    else { abort(); }
  */
}

int game_get_next_number(cgame g, uint i, uint j, direction dir, uint dist)
{
  checkparams(g, i, j);
  if (dist >= 3) {
    abort();
  }

  square value = game_get_next_square(g, i, j, dir, dist);
  printf("value : %d\n", value);
  if (value == S_EMPTY) {
    return -1;
  }
  else if (value == S_IMMUTABLE_ZERO || value == S_ZERO) {
    return 0;
  }
  else if (value == S_IMMUTABLE_ONE || value == S_ONE) {
    return 1;
  }
  else {
    printf("ça s'arrête juste après\n");
    abort();
  }
}

bool game_is_empty(cgame g, uint i, uint j)
{
  checkparams(g, i, j);

  if (g->wrapping == true && (i >= g->height || j >= g->width)) {
    uint* tup = changecoords(g->height, g->width, i, j);
    i = tup[0];
    j = tup[1];
    free(tup);
  }

  square value = g->tab[i][j];

  if (value == S_EMPTY) {
    return true;
  }
  return false;
}

bool game_is_immutable(cgame g, uint i, uint j)
{
  checkparams(g, i, j);

  if (g->wrapping == true && (i >= g->height || j >= g->width)) {
    uint* tup = changecoords(g->height, g->width, i, j);
    i = tup[0];
    j = tup[1];
    free(tup);
  }

  square value = g->tab[i][j];

  if (value == S_IMMUTABLE_ZERO || value == S_IMMUTABLE_ONE) {
    return true;
  }
  return false;
}

int game_has_error(cgame g, uint i, uint j)
{
  checkparams(g, i, j);
  printf("hola\n");
  if (i < 0 || j < 0) {
    abort();
  }
  printf("hola2\n");
  bool empty = game_is_empty(g, i, j);
  if (empty == true) {
    return 0;
  }
  printf("hola3\n");
  int valueX = game_get_number(g, i, j);
  int cptI = 0;
  int cptJ = 0;

  for (int index = 0; index < DEFAULT_SIZE; index++) {
    if (game_get_number(g, index, j) == valueX) {
      cptI += 1;
    }
    if (game_get_number(g, i, index) == valueX) {
      cptJ += 1;
    }
  }
  printf("hola4\n");
  // modif kimia (le prof m'a dit qu'un truc comme ça ça marchait) (à la place du truc au-dessus)
  for (int index = 0; index < DEFAULT_SIZE; index++) {
    cptI += (game_get_number(g, index, j) == valueX);  // ajoute 1 si true, 0 sinon
    cptJ += (game_get_number(g, i, index) == valueX);
  }
  printf("hola5\n");
  if (cptI > 3 || cptJ > 3) {
    return ERROR_CODE;
  }
  printf("hola6\n");
  int valueY;
  int valueZ;
  direction dir[] = { UP, UP, UP, DOWN, DOWN, DOWN, LEFT, LEFT, LEFT, RIGHT, RIGHT, RIGHT };

  int distY = 1;
  int distZ[] = { 2, 1, 2, 2, 1, 2 };
  int cases = 0;
  int card = 0;

  for (; cases < 6; cases++) {
    valueY = game_get_next_number(g, i, j, dir[card], distY);
    printf("ahhhhhhh\n");
    valueZ = game_get_next_number(g, i, j, dir[card + 1], distZ[cases]);

    if (valueX == valueY && valueX == valueZ && valueY == valueZ) {
      return ERROR_CODE;
    }
    card += 2;
  }
  printf("hola7\n");
  if (g->unique == true) {
    for (int comphei = 1; comphei < g->height; comphei++) {
      int indexwid = 0;
      while (indexwid < g->width) {
        if (g->tab[i][indexwid] == g->tab[comphei][indexwid]) {
          indexwid++;
        }
        else {
          break;
        }
      }
      if (indexwid == g->width) {
        return ERROR_CODE;
      }
    }
  }
  printf("hi\n");
  return 0;
}

bool game_check_move(cgame g, uint i, uint j, square s)
{
  if (g == NULL) {
    abort();
  }

  if (i < 0 || j < 0) return false;

  if (g->wrapping == true && (i >= g->height || j >= g->width)) {
    uint* tup = changecoords(g->height, g->width, i, j);
    i = tup[0];
    j = tup[1];
    free(tup);
  }

  square value = g->tab[i][j];

  if (value == S_IMMUTABLE_ZERO || value == S_IMMUTABLE_ONE || s == S_IMMUTABLE_ZERO || s == S_IMMUTABLE_ONE) {
    return false;
  }
  return true;
}

void game_play_move(game g, uint i, uint j, square s)
{
  checkparams(g, i, j);
  if (s != S_EMPTY && s != S_ONE && s != S_ZERO) {
    abort();
  }

  if (g->wrapping == true && (i >= g->height || j >= g->width)) {
    uint* tup = changecoords(g->height, g->width, i, j);
    i = tup[0];
    j = tup[1];
    free(tup);
  }
  if (g->tab[i][j] == S_IMMUTABLE_ONE || g->tab[i][j] == S_IMMUTABLE_ONE) {
    abort();
  }
  move* m = (move*)malloc(sizeof(move));
  m->i = i;
  m->j = j;
  m->squareBefore = game_get_square(g, i, j);
  m->squarePlayed = s;
  free(g->wasted);
  queue_push_tail(g->movments, m);
  g->tab[i][j] = s;
}

bool game_is_over(cgame g)
{
  if (g == NULL) abort();
  int compt_h_zero = 0, compt_h_one = 0, compt_v_zero = 0, compt_v_one = 0;
  for (int i = 0; i < g->width; i++) {
    for (int j = 0; j < g->height; j++) {
      if (g->tab[i][j] == S_EMPTY || game_has_error(g, i, j)) {
        return false;
      }
      compt_h_one += (g->tab[i][j] == S_IMMUTABLE_ONE) || (g->tab[i][j] == S_ONE);
      compt_h_zero += (g->tab[i][j] == S_IMMUTABLE_ZERO) || (g->tab[i][j] == S_ZERO);
      compt_v_one += (g->tab[j][i] == S_IMMUTABLE_ONE) || (g->tab[j][i] == S_ONE);
      compt_v_zero += (g->tab[j][i] == S_IMMUTABLE_ZERO) || (g->tab[j][i] == S_ZERO);
      // printf("%d %d %d %d\n", compt_h_one, compt_h_zero, compt_v_one, compt_v_zero);
      if (compt_h_one != compt_h_zero || compt_v_one != compt_v_zero) {
        return false;
      }
      compt_h_one = 0, compt_h_zero = 0, compt_v_one = 0, compt_v_zero = 0;
    }
    // ça marche peut-être pas
  }
  return true;
}

void game_restart(game g)
{
  if (g == NULL) abort();
  for (int i = 0; i < g->width; i++) {
    for (int j = 0; j < g->height; j++) {
      if (g->tab[i][j] != S_IMMUTABLE_ONE && g->tab[i][j] != S_IMMUTABLE_ZERO) {
        g->tab[i][j] = S_EMPTY;
      }
    }
  }
  if (queue_is_empty(g->movments)) {
    queue_free(g->movments);
  }
  if (queue_is_empty(g->wasted)) {
    queue_free(g->wasted);
  }
}
