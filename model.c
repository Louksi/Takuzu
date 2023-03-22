#include "model.h"

#include <SDL.h>
#include <SDL_image.h>  // required to load transparent texture from PNG
#include <SDL_ttf.h>    // required to use TTF fonts
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "game_ext.h"
#include "game_tools.h"
/* **************************************************************** */

struct Env_t {
  /* PUT YOUR VARIABLES HERE */
  SDL_Texture* background;
  SDL_Texture* white;
  SDL_Texture* black;
  SDL_Texture* immutable_white;
  SDL_Texture* immutable_black;
  int x, y;
  int nb_cols, nb_rows;
};

/* **************************************************************** */
void drawGridLines(SDL_Renderer* ren, int height, int width, int spacing_width, int spacing_height)
{
  int x, y;

  SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);

  for (x = 0; x < width; x += spacing_width) {
    SDL_RenderDrawLine(ren, x, 0, x, height);
  }

  for (y = 0; y < width; y += spacing_height) {
    SDL_RenderDrawLine(ren, 0, y, width, y);
  }
}

Env* init(SDL_Window* win, SDL_Renderer* ren, int argc, char* argv[])
{
  Env* env = malloc(sizeof(struct Env_t));

  /* PUT YOUR CODE HERE TO INIT TEXTURES, ... */

  PRINT("Move the bomb with keyboard arrows and move Mario with mouse.\n");
  PRINT("Press ESC to quit. Enjoy this SDL2 sample!\n");

  /* get current window size */
  int w, h;
  SDL_GetWindowSize(win, &w, &h);

  /* init positions */

  // TO DO : init the immutable squares

  // TO DO : init background, see below

  /* init background texture from PNG image */
  // env->background = IMG_LoadTexture(ren, BACKGROUND);
  // if (!env->background) ERROR("IMG_LoadTexture: %s\n", BACKGROUND);

  // this doesn't work idk why
  /*if (argc > 1) {
    game g = game_load(argv[1]);
    env->nb_cols = game_nb_cols(g);
    env->nb_rows = game_nb_rows(g);
  }
  else {
    env->nb_cols = 6;
    env->nb_rows = 6;
  }*/

  env->nb_cols = 6;
  env->nb_rows = 6;
  return env;
}

/* **************************************************************** */

void render(SDL_Window* win, SDL_Renderer* ren, Env* env)
{
  /* PUT YOUR CODE HERE TO RENDER TEXTURES, ... */
  /* get current window size */
  int w, h;
  SDL_GetWindowSize(win, &w, &h);

  // SDL_Rect rect;

  /* render background texture */
  // SDL_RenderCopy(ren, env->background, NULL, NULL); /* stretch it */

  /* render texture */
  /*SDL_QueryTexture(env->.., NULL, NULL, &rect.w, &rect.h);
  rect.x = env->mario_x - rect.w / 2;
  rect.y = env->mario_y - rect.h / 2;
  SDL_RenderCopy(ren, env->..., NULL, &rect);*/

  // init the color of the background
  SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);
  SDL_RenderClear(ren);

  // init the grid
  // we should define somewhere the size of the grid max that we want so that it does not take all the screen
  int spacing_width = w / env->nb_cols;

  int spacing_height = h / env->nb_rows;
  drawGridLines(ren, w, h, spacing_width, spacing_height);
}

/* **************************************************************** */

bool process(SDL_Window* win, SDL_Renderer* ren, Env* env, SDL_Event* e)
{
  /* PUT YOUR CODE HERE TO PROCESS EVENTS */
  int w, h;
  SDL_GetWindowSize(win, &w, &h);

  if (e->type == SDL_QUIT) {
    return true;
  }

  /* other events here */

  return false;
}

/* **************************************************************** */

void clean(SDL_Window* win, SDL_Renderer* ren, Env* env)
{
  /* PUT YOUR CODE HERE TO CLEAN MEMORY */
  SDL_DestroyTexture(env->background);
  // SDL_DestroyTexture(env->...); destroy every SDL_Texture in Env

  free(env);
}

/* **************************************************************** */
