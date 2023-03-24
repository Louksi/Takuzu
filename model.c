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
  game g;
  int nb_cols, nb_rows;
};

/* **************************************************************** */
void drawGridLines(SDL_Renderer* ren, Env* env, int height, int width, int spacing)
{
  int OriginX, OriginY;

  OriginX = (width / 2) - (env->nb_cols / 2)*spacing;
  OriginY = (height / 2) - (env->nb_rows / 2)*spacing;

  SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);

  for (int x = 0; x < env->nb_cols*spacing+1; x += spacing) {
    SDL_RenderDrawLine(ren, OriginX + x, OriginY, OriginX+x, OriginY+(env->nb_rows)*spacing);
  }

  for (int y = 0; y < env->nb_rows*spacing+1; y += spacing) {
    SDL_RenderDrawLine(ren, OriginX, OriginY+y, OriginX+(env->nb_cols)*spacing, OriginY+y);
  }
}

Env* init(SDL_Window* win, SDL_Renderer* ren, int argc, char* argv[])
{
  Env* env = malloc(sizeof(struct Env_t));

  /* PUT YOUR CODE HERE TO INIT TEXTURES, ... */

  PRINT("Click on a tile to change it's value, use the side buttons to your liking\n");
  PRINT("Press ESC to quit. Enjoy this SDL2 sample!\n");

  /* get current window size */
  int w, h;
  SDL_GetWindowSize(win, &w, &h);

  /* init positions */

  // TO DO : init the immutable squares

  // this doesn't work idk why
  if (argc > 1) {
    game g = game_load(argv[1]);
    env->nb_cols = game_nb_cols(g);
    env->nb_rows = game_nb_rows(g);
  }
  else {
    game g = game_default();
    env->nb_cols = 4;
    env->nb_rows = 2;
  }
  return env;
}

/* **************************************************************** */

void render(SDL_Window* win, SDL_Renderer* ren, Env* env)
{
  /* PUT YOUR CODE HERE TO RENDER TEXTURES, ... */
  /* get current window size */
  int spacing = 60;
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

  drawGridLines(ren, env, w, h, spacing);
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
