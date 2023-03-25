#include "model.h"

#include <SDL.h>
#include <SDL_image.h>  // required to load transparent texture from PNG
#include <SDL_ttf.h>    // required to use TTF fonts
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "SDL2/SDL_image.h"  // je l'ai rajouté pour pouvoir mettre des .jpg et autres (pas que bmp)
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
  SDL_Texture* solve;

  int x, y;
  game g;
  int nb_cols, nb_rows;
};

/* **************************************************************** */
void drawGridLines(SDL_Renderer* ren, Env* env, int height, int width, int spacing, int GridThickness)
{
  int OriginX, OriginY;

  OriginX = (width / 2) - (env->nb_cols / 2) * spacing;
  OriginY = (height / 2) - (env->nb_rows / 2) * spacing;

  SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);

  SDL_Rect currentLine;

  for (int x = 0; x < env->nb_cols * spacing + 1; x += spacing) {
    currentLine.x = OriginX + x;
    currentLine.y = OriginY;
    currentLine.w = GridThickness;
    currentLine.h = (env->nb_rows) * spacing+GridThickness;
    SDL_RenderDrawRect(ren, &currentLine);
    SDL_RenderFillRect(ren, &currentLine);
    // SDL_RenderDrawLine(ren, OriginX + x, OriginY, OriginX + x, OriginY + (env->nb_rows) * spacing);
  }

  for (int y = 0; y < env->nb_rows * spacing + 1; y += spacing) {
    currentLine.x = OriginX;
    currentLine.y = OriginY + y;
    currentLine.w = (env->nb_cols) * spacing+GridThickness;
    currentLine.h = GridThickness;
    SDL_RenderDrawRect(ren, &currentLine);
    SDL_RenderFillRect(ren, &currentLine);
    // SDL_RenderDrawLine(ren, OriginX, OriginY + y, OriginX + (env->nb_cols) * spacing, OriginY + y);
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
  SDL_SetRenderDrawColor(ren, 253, 217, 189, 255);
  SDL_RenderClear(ren);

  // init the grid
  // we should define somewhere the size of the grid max that we want so that it does not take all the screen

  drawGridLines(ren, env, w, h, spacing, 5);

  SDL_Surface* restartButton = IMG_Load("button_restart.png");
  SDL_Surface* quitButton = IMG_Load("button_quit.png");
  SDL_Surface* solveButton = IMG_Load("button_solve.png");

  if (!restartButton) {
    printf("Erreur de chargement de l'image ici : %s", SDL_GetError());
    return;
  }

  int buttonWidth1 = restartButton->w / 10;
  int buttonHeight1 = restartButton->h / 10;
  int buttonWidth2 = quitButton->w / 10;
  int buttonHeight2 = quitButton->h / 10;
  int buttonWidth3 = solveButton->w / 10;
  int buttonHeight3 = solveButton->h / 10;

  int buttonX = w - 50;
  int buttonY1 = 100;
  int buttonY2 = buttonY1 + buttonHeight1 + 50;
  int buttonY3 = buttonY2 + buttonHeight2 + 50;

  SDL_Texture* restartButtonTexture = SDL_CreateTextureFromSurface(ren, restartButton);
  SDL_Texture* quitButtonTexture = SDL_CreateTextureFromSurface(ren, quitButton);
  SDL_Texture* solveButtonTexture = SDL_CreateTextureFromSurface(ren, solveButton);

  env->solve = solveButtonTexture;

  SDL_FreeSurface(restartButton);
  SDL_FreeSurface(quitButton);
  SDL_FreeSurface(solveButton);

  SDL_Rect buttonRect1 = { buttonX - buttonWidth1, buttonY1, buttonWidth1, buttonHeight1 };
  SDL_Rect buttonRect2 = { buttonX - buttonWidth2, buttonY2, buttonWidth2, buttonHeight2 };
  SDL_Rect buttonRect3 = { buttonX - buttonWidth3, buttonY3, buttonWidth3, buttonHeight3 };

  // SDL_Rect restartButtonRect = { OriginX, OriginY, restartButton->w/5 , restartButton->h /5};
  SDL_RenderCopy(ren, restartButtonTexture, NULL, &buttonRect1);  // Affiche ma texture sur touts l'écran

  SDL_Rect quiButtonRect = { 550, 20, 80, 40 };
  SDL_RenderCopy(ren, quitButtonTexture, NULL, &buttonRect2);  // Affiche ma texture sur touts l'écran

  SDL_Rect solveButtonRect = { 550, 20, 80, 40 };
  SDL_RenderCopy(ren, solveButtonTexture, NULL, &buttonRect3);  // Affiche ma texture sur touts l'écran

  SDL_RenderPresent(ren);
}

/* **************************************************************** */

bool process(SDL_Window* win, SDL_Renderer* ren, Env* env, SDL_Event* e)
{
  int w, h;
  SDL_GetWindowSize(win, &w, &h);

  /* generic events */
  if (e->type == SDL_QUIT) {
    return true;
  }
  /* Android events */
#ifdef __ANDROID__
  else if (e->type == SDL_FINGERDOWN) {
    env->mario_x = e->tfinger.x * w; /* tfinger.x, normalized in [0..1] */
    env->mario_y = e->tfinger.y * h; /* tfinger.y, normalized in [0..1] */
  }
  /* other events */
#else
  else if (e->type == SDL_MOUSEBUTTONDOWN) {
    int textureWidth, textureHeight;
    SDL_QueryTexture(env->solve, NULL, NULL, &textureWidth, &textureHeight);
    printf("%d %d\n", textureWidth, textureHeight);
    SDL_Rect buttonRect1 = { 0, 0, textureWidth, textureHeight };
    if (true) {
      printf("Button clicked!\n");
    }
  }
  else if (e->type == SDL_KEYDOWN) {
    switch (e->key.keysym.sym) {
    }
#endif
}
return false; /* don't quit */
}

/* **************************************************************** */

void clean(SDL_Window* win, SDL_Renderer* ren, Env* env)
{
  /* PUT YOUR CODE HERE TO CLEAN MEMORY */
  SDL_DestroyTexture(env->background);
  // SDL_DestroyTexture(env->...); destroy every SDL_Texture in Env
  SDL_DestroyTexture(env->white);
  SDL_DestroyTexture(env->black);
  SDL_DestroyTexture(env->immutable_white);
  SDL_DestroyTexture(env->immutable_black);
  SDL_DestroyTexture(env->solve);

  game_delete(env->g);

  free(env);
}

/* **************************************************************** */
