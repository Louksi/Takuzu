#include "model.h"

#include <SDL.h>
#include <SDL_image.h>  // required to load transparent texture from PNG
#include <SDL_ttf.h>    // required to use TTF fonts
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "SDL2/SDL_image.h"  // je l'ai rajouté pour pouvoir mettre des .jpg et autres (pas que bmp)
#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_tools.h"

#define PI 3.14159265358979323846

/* **************************************************************** */

struct Env_t {
  /* PUT YOUR VARIABLES HERE */
  // game textures //
  SDL_Texture* background;
  SDL_Texture* white;
  SDL_Texture* black;
  SDL_Texture* immutable_white;
  SDL_Texture* immutable_black;
  // button textures //
  SDL_Texture* title;
  SDL_Texture* restartButtonTexture;
  SDL_Texture* solveButtonTexture;
  SDL_Texture* quitButtonTexture;
  SDL_Texture* undoButtonTexture;
  SDL_Texture* redoButtonTexture;
  SDL_Texture* helpButtonTexture;
  // arrays //
  SDL_Rect* buttonsRect;
  SDL_Rect* squares;
  // grid info //
  int originX, originY;
  int x, y;
  double deltaTime;
  // game info //
  game g;
  int nb_cols, nb_rows;
};

/* **************************************************************** */
float c_lerp(float a, float b, float t) { return a + t * (b - a); }

void squares(SDL_Renderer* ren, Env* env, int height, int width, int spacing, int GridThickness)
{
  int OriginX, OriginY;

  OriginX = (height / 2) - (env->nb_cols / 2) * spacing - GridThickness / 2;
  OriginY = (width / 2) - (env->nb_rows / 2) * spacing - GridThickness / 2;

  for (int i = 0; i < env->nb_rows; i++) {
    for (int j = 0; j < env->nb_cols; j++) {
      int x, y;
      x = OriginX + i * spacing + GridThickness;
      y = OriginY + j * spacing + GridThickness;
      SDL_Rect buttonRect3 = { x, y, spacing - GridThickness, spacing - GridThickness };
      env->squares[i + j * env->nb_cols] = buttonRect3;
    }
  }
}

void drawGridLines(SDL_Renderer* ren, Env* env, int height, int width, int spacing, int GridThickness)
{
  int OriginX, OriginY;

  OriginX = (width / 2) - (env->nb_cols / 2) * spacing - GridThickness / 2;
  OriginY = (height / 2) - (env->nb_rows / 2) * spacing - GridThickness / 2;
  env->originX = OriginX;
  env->originY = OriginY;
  SDL_SetRenderDrawColor(ren, 246, 243, 228, 255);

  SDL_Rect currentLine;  // we will use rectangles to draw thick lines as SDL does not provide an other way

  for (int x = 0; x < env->nb_cols * spacing + 1; x += spacing) {
    currentLine.x = OriginX + x;
    currentLine.y = OriginY;
    currentLine.w = GridThickness;
    currentLine.h = (env->nb_rows) * spacing + GridThickness;
    SDL_RenderDrawRect(ren, &currentLine);
    SDL_RenderFillRect(ren, &currentLine);
  }

  for (int y = 0; y < env->nb_rows * spacing + 1; y += spacing) {
    currentLine.x = OriginX;
    currentLine.y = OriginY + y;
    currentLine.w = (env->nb_cols) * spacing + GridThickness;
    currentLine.h = GridThickness;
    SDL_RenderDrawRect(ren, &currentLine);  // we draw the rectangle on the screen
    SDL_RenderFillRect(ren, &currentLine);  // we fill it with the actual draw color
  }
}

void drawTitle(SDL_Renderer* ren, Env* env, int h, int w, int spacing, int GridThickness)
{
  int titleWidth;
  int titleHeight;

  SDL_QueryTexture(env->title, NULL, NULL, &titleWidth, &titleHeight);

  env->deltaTime = c_lerp(env->deltaTime, PI, 0.1);
  env->deltaTime = fmod(env->deltaTime, 2 * PI);

  titleHeight = titleHeight / 5;
  titleWidth = titleWidth / 5;

  int xOffset = titleWidth / 2;
  int yOffset = titleHeight / 2 + 20 + (sin(env->deltaTime) * 5);

  SDL_Rect titlePlacement = { w / 2 - xOffset, h / 2 - ((env->nb_rows / 2 + 1) * spacing + yOffset), titleWidth, titleHeight };
  SDL_RenderCopy(ren, env->title, NULL, &titlePlacement);
}

Env* init(SDL_Window* win, SDL_Renderer* ren, int argc, char* argv[])
{
  Env* env = malloc(sizeof(struct Env_t));

  SDL_Surface* titleSurface = IMG_Load("takuzuLogo.png");
  env->title = SDL_CreateTextureFromSurface(ren, titleSurface);
  SDL_FreeSurface(titleSurface);

  env->deltaTime = 0;

  PRINT("Click on a tile to change it's value, use the side buttons to your liking\n");
  PRINT("Press ESC to quit. Enjoy this SDL2 sample!\n");
  SDL_SetWindowSize(win, 960, 940);

  /* get current window size */
  // int spacing = 60; // DECOMMENTER SI ON REMET LE TABLEAU DE BOUTONS DANS INIT
  int w, h;
  SDL_GetWindowSize(win, &w, &h);

  /* init positions */

  // init game info
  if (argc > 1) {
    env->g = game_load(argv[1]);
    env->nb_cols = game_nb_cols(env->g);
    env->nb_rows = game_nb_rows(env->g);
  }
  else {
    env->g = game_default();
    env->nb_cols = 6;  // game_nb_cols(env->g);
    env->nb_rows = 6;  // game_nb_rows(env->g);
  }

  // init array storing squares
  env->squares = (SDL_Rect*)malloc(game_nb_cols(env->g) * game_nb_rows(env->g) * sizeof(SDL_Rect));

  // init game state textures
  SDL_Surface* whiteSquare = IMG_Load("squareWhite.png");
  SDL_Surface* whiteImmutSquare = IMG_Load("squareImmutWhite.png");
  SDL_Surface* blackSquare = IMG_Load("squareBlack.png");
  SDL_Surface* blackImmutSquare = IMG_Load("squareImmutBlack.png");

  if (!whiteSquare || !whiteImmutSquare || !blackSquare || !blackImmutSquare) {
    printf("Erreur de chargement de l'image ici : %s", SDL_GetError());
    return env;
  }

  // load game states in environment variables
  env->white = SDL_CreateTextureFromSurface(ren, whiteSquare);
  env->immutable_white = SDL_CreateTextureFromSurface(ren, whiteImmutSquare);
  env->black = SDL_CreateTextureFromSurface(ren, blackSquare);
  env->immutable_black = SDL_CreateTextureFromSurface(ren, blackImmutSquare);

  // free game state surfaces
  SDL_FreeSurface(whiteSquare);
  SDL_FreeSurface(whiteImmutSquare);
  SDL_FreeSurface(blackSquare);
  SDL_FreeSurface(blackImmutSquare);

  // init button textures
  SDL_Surface* restartButton = IMG_Load("restartButton.png");
  SDL_Surface* solveButton = IMG_Load("solveButton.png");
  SDL_Surface* quitButton = IMG_Load("quitButton.png");

  SDL_Surface* undoButton = IMG_Load("undoButton.png");
  SDL_Surface* redoButton = IMG_Load("redoButton.png");
  SDL_Surface* helpButton = IMG_Load("helpButton.png");

  if (!restartButton || !solveButton || !quitButton || !undoButton || !redoButton || !helpButton) {
    printf("Erreur de chargement de l'image ici : %s", SDL_GetError());
    return env;
  }

  // loads buttons in environment variables
  env->restartButtonTexture = SDL_CreateTextureFromSurface(ren, restartButton);
  env->solveButtonTexture = SDL_CreateTextureFromSurface(ren, solveButton);
  env->quitButtonTexture = SDL_CreateTextureFromSurface(ren, quitButton);
  env->undoButtonTexture = SDL_CreateTextureFromSurface(ren, undoButton);
  env->redoButtonTexture = SDL_CreateTextureFromSurface(ren, redoButton);
  env->helpButtonTexture = SDL_CreateTextureFromSurface(ren, helpButton);

  // free button surfaces
  SDL_FreeSurface(restartButton);
  SDL_FreeSurface(solveButton);
  SDL_FreeSurface(quitButton);
  SDL_FreeSurface(undoButton);
  SDL_FreeSurface(redoButton);
  SDL_FreeSurface(helpButton);

  return env;
}

/* **************************************************************** */

void render(SDL_Window* win, SDL_Renderer* ren, Env* env)
{
  /* PUT YOUR CODE HERE TO RENDER TEXTURES, ... */
  /* get current window size */
  int spacing = 60;
  int GridThickness = 5;
  int w, h;
  SDL_GetWindowSize(win, &w, &h);

  // init the color of the background
  SDL_SetRenderDrawColor(ren, 253, 217, 189, 255);
  SDL_RenderClear(ren);

  // init the grid
  // we should define somewhere the size of the grid max that we want so that it does not take all the screen

  drawGridLines(ren, env, h, w, spacing, GridThickness);
  drawTitle(ren, env, h, w, spacing, GridThickness);

  squares(ren, env, w, h, spacing, GridThickness);

  /*int buttonY4 = 200;
  int buttonY5 = buttonY4 + buttonHeight + 25;
  int buttonY6 = buttonY5 + buttonHeight + 25;*/

  /// bouger ça dans init sans que ça pose souci ///
  // init button textures
  SDL_Surface* restartButton = IMG_Load("restartButton.png");

  // every button has the same width and height
  int buttonWidth = restartButton->w / 15;
  int buttonHeight = restartButton->h / 15;

  int buttonY1 = (h - buttonHeight * 3 - 25 * 2) / 2;
  int buttonY2 = buttonY1 + buttonHeight + 25;
  int buttonY3 = buttonY2 + buttonHeight + 25;

  // init array storing buttons
  int endGrid;
  endGrid = env->originX + env->nb_cols * spacing;
  SDL_Rect buttonRect1 = { endGrid + (w - endGrid - buttonWidth) / 2, buttonY1, buttonWidth, buttonHeight };
  SDL_Rect buttonRect2 = { endGrid + (w - endGrid - buttonWidth) / 2, buttonY2, buttonWidth, buttonHeight };
  SDL_Rect buttonRect3 = { endGrid + (w - endGrid - buttonWidth) / 2, buttonY3, buttonWidth, buttonHeight };

  SDL_Rect buttonRect4 = { (env->originX - buttonWidth) / 2, buttonY1, buttonWidth, buttonHeight };
  SDL_Rect buttonRect5 = { (env->originX - buttonWidth) / 2, buttonY2, buttonWidth, buttonHeight };
  SDL_Rect buttonRect6 = { (env->originX - buttonWidth) / 2, buttonY3, buttonWidth, buttonHeight };

  SDL_Rect* buttonsRect = (SDL_Rect*)malloc(6 * sizeof(SDL_Rect));

  buttonsRect[0] = buttonRect1;
  buttonsRect[1] = buttonRect2;
  buttonsRect[2] = buttonRect3;
  buttonsRect[3] = buttonRect4;
  buttonsRect[4] = buttonRect5;
  buttonsRect[5] = buttonRect6;

  env->buttonsRect = buttonsRect;

  // free button surfaces
  SDL_FreeSurface(restartButton);
  /// fin du bloc à bouger ///

  // printf("rendering buttons\n");
  SDL_RenderCopy(ren, env->restartButtonTexture, NULL, &env->buttonsRect[0]);
  SDL_RenderCopy(ren, env->solveButtonTexture, NULL, &env->buttonsRect[1]);
  SDL_RenderCopy(ren, env->quitButtonTexture, NULL, &env->buttonsRect[2]);
  SDL_RenderCopy(ren, env->undoButtonTexture, NULL, &env->buttonsRect[3]);
  SDL_RenderCopy(ren, env->redoButtonTexture, NULL, &env->buttonsRect[4]);
  SDL_RenderCopy(ren, env->helpButtonTexture, NULL, &env->buttonsRect[5]);

  // fill the squares !!

  // SDL_Rect buttonRect = { 0, 0, 100, 100 }; // variable inutilisée
  // for (int i = 0; i < (game_nb_cols(env->g) * game_nb_rows(env->g)); i++) {
  //   SDL_RenderCopy(ren, texture, NULL, &env->squares[i]);
  // }
  // printf("rendering squares\n");

  for (int j = 0; j < env->nb_cols; j++) {
    for (int i = 0; i < env->nb_rows; i++) {
      int k = j + i * env->nb_cols;
      switch (game_get_square(env->g, i, j)) {
        case S_EMPTY:
          SDL_RenderCopy(ren, NULL, NULL, &env->squares[k]);
          break;
        case S_ONE:
          SDL_RenderCopy(ren, env->white, NULL, &env->squares[k]);
          break;
        case S_IMMUTABLE_ONE:
          SDL_RenderCopy(ren, env->immutable_white, NULL, &env->squares[k]);
          break;
        case S_ZERO:
          SDL_RenderCopy(ren, env->black, NULL, &env->squares[k]);
          break;
        case S_IMMUTABLE_ZERO:
          SDL_RenderCopy(ren, env->immutable_black, NULL, &env->squares[k]);
          break;
      }
    }
  }

  // end

  SDL_RenderPresent(ren);
}

/* **************************************************************** */

// helper process: IS_INSIDE
bool is_inside(int x, int y, int bound_left, int bound_right, int bound_up, int bound_down)
{
  return ((x <= bound_right && x >= bound_left) && (y <= bound_up && y >= bound_down));
}

bool process(SDL_Window* win, SDL_Renderer* ren, Env* env, SDL_Event* e)
{
  int w, h;
  SDL_GetWindowSize(win, &w, &h);

  /* generic events */
  if (e->type == SDL_QUIT) {
    return true;
  }

  // keyboard events //
  else if (e->type == SDL_KEYUP) {
    switch (e->key.keysym.sym) {
      case SDLK_q:
        printf("Q was pressed\n");
        // create a function that tells 'shame' and blocks the current game (can't place nor change anything)
        // wait some time then quits
        return true;
      case SDLK_h:
        printf("H was pressed\n");
        // create a function that displays the help message
        break;

      case SDLK_r:
        // displays we are restarting the game
        game_restart(env->g);
        break;
      case SDLK_z:
        // displays undo
        game_undo(env->g);
        break;

      case SDLK_y:
        // displays redo
        game_redo(env->g);
        break;

      case SDLK_s:
        // je sais pas si on la fait mais même merde
        // displays saving...
        game_save(env->g, "takuzu_game_save.txt");
        break;
    }
  }

  // mouse events //
  // on prend que les clics du left button ici //
  // il me faut des coordonnées pour les box des boutons et des cases (omg comment on va faire ça si la grille est muable en fx
  // des hauteurs largeurs !!!) donc ça sera du decoy pour le moment j'ai créé une fonction 'is_inside' qui prend x, y et les 4
  // boundaries
  else if (e->type == SDL_MOUSEBUTTONDOWN && e->button.button == SDL_BUTTON_LEFT) {
    for (int i = 0; i < 6; i++) {
      int mouseX = e->button.x;
      int mouseY = e->button.y;
      if (mouseX >= env->buttonsRect[i].x && mouseX < env->buttonsRect[i].x + env->buttonsRect[i].w &&
          mouseY >= env->buttonsRect[i].y && mouseY < env->buttonsRect[i].y + env->buttonsRect[i].h) {
        if (i == 0) {
          printf("restart!\n");
          game_restart(env->g);
        }
        else if (i == 1) {
          printf("solve!\n");
          // displays solution (if no solution, the game is unchanged)
          game_solve(env->g);
        }
        else if (i == 2) {
          printf("quit!\n");
          // create a function that tells 'shame' and blocks the current game (can't place nor change anything)
          // wait some time then quits
          // clean??
          // return true;
        }
        else if (i == 3) {
          printf("undo!\n");
          // displays undo
          game_undo(env->g);
        }
        else if (i == 4) {
          printf("redo!\n");
          // displays redo
          game_redo(env->g);
        }
        else if (i == 5) {
          printf("help!\n");
          // create a function that displays the help message
        }
      }
    }
  }

  /*
        else if (is_inside(e->button.x, e->button.y, decoyGridX1, decoyGridX2, decoyGridY1, decoyGridY2)){
          // bon les problèmes arrivent ici:
          // si on est dans la grille, on veut pouvoir ajouter la texture au bon endroit,
          // on veut que si on clique à n'importe quel endroit de la grille, on puisse ajouter le square correspondant au clic
     (clic 1 = white, clic 2 = black, clic 3 = empty)
          // à la bonne place (genre si on clique pas au milieu de la case, que ça mette quand même le carré correct et au bon
     endroit)

          // changement des textures en fx du clic
          // bon soit je récup la valeur actuelle de la texture qui est posée au carré qu'on veut changer, et en fonction, je
     lui dis d'afficher celle que je veux ensuite
          // c'est faisable mais je sais pas comment récup le carré précédent (et mettre le prochain non plus accessoirement)
          // donc pour l'instant je vais juste faire en sorte que chaque carré ait un nb de clics différents

          if (e->button.clicks == 1){   // un seul clic sur left button
            // là le souci si on play sur un immutable ça abort... again faut que je capte comment récup le i,j
            // bon on imagine qu'on a les cases i, j
            if (game_is_immutable(e->g, decoyCaseI, decoyCaseJ)){
              // displays can't play on immutable
            }
            else{
              // displays playing a White
              game_play_move(e->g, decoyCaseI, decoyCaseJ, S_ONE);
            }
          }
          else if (e->button.clicks == 2){   // deux clics sur left button
            if (game_is_immutable(e->g, decoyCaseI, decoyCaseJ)){
              // displays can't play on immutable
            }
            else{
              // displays playing a Black
              game_play_move(e->g, decoyCaseI, decoyCaseJ, S_ZERO);
            }
          }
          else if (e->button.clicks == 3){   // trois clics sur left button
            if (game_is_immutable(e->g, decoyCaseI, decoyCaseJ)){
              // displays can't play on immutable
            }
            else{
              // displays playing an Empty
              game_play_move(e->g, decoyCaseI, decoyCaseJ, S_EMPTY);
            }
          }

          // check les erreurs
          if (game_has_error(e->g, decoyCaseI, decoyCaseJ) == ERROR_CODE){
            // un seul square pour montrer l'erreur pour le moment
            // display error at square i, j
          }

          // check si le jeu est fini
          if (game_is_over(e->g)){
            // display 'congratulation'
            // freeze le game
            // NE PAS SUPPR LE GAME?
          }

        }
      }
  */
  //}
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

  // tous les SDL_FreeSurface() sont dans render

  game_delete(env->g);

  free(env->buttonsRect);
  free(env->buttonsRect);

  free(env);
}

/* **************************************************************** */
