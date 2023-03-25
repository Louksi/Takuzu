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
  SDL_Rect* buttonsRect;
  SDL_Rect* squares;
  int x, y;
  game g;
  int nb_cols, nb_rows;
};

/* **************************************************************** */
void drawGridLines(SDL_Renderer* ren, Env* env, int height, int width, int spacing, int GridThickness)
{
  int OriginX, OriginY;

  OriginX = (width / 2) - (env->nb_cols / 2) * spacing - GridThickness / 2;
  OriginY = (height / 2) - (env->nb_rows / 2) * spacing - GridThickness / 2;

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

  // init the color of the background
  SDL_SetRenderDrawColor(ren, 253, 217, 189, 255);
  SDL_RenderClear(ren);

  // init the grid
  // we should define somewhere the size of the grid max that we want so that it does not take all the screen

  drawGridLines(ren, env, w, h, spacing, 5);

  SDL_Surface* restartButton = IMG_Load("restartButton.png");
  SDL_Surface* solveButton = IMG_Load("solveButton.png");
  SDL_Surface* quitButton = IMG_Load("quitButton.png");

  SDL_Surface* undoButton = IMG_Load("undoButton.png");
  SDL_Surface* redoButton = IMG_Load("redoButton.png");
  SDL_Surface* helpButton = IMG_Load("helpButton.png");

  if (!restartButton || !solveButton || !quitButton || !undoButton || !redoButton || !helpButton) {
    printf("Erreur de chargement de l'image ici : %s", SDL_GetError());
    return;
  }

  // every button has the same width and height
  int buttonWidth = restartButton->w / 15;
  int buttonHeight = restartButton->h / 15;

  int buttonY1 = 150;
  int buttonY2 = buttonY1 + buttonHeight + 50;
  int buttonY3 = buttonY2 + buttonHeight + 50;

  int buttonY4 = 150;
  int buttonY5 = buttonY4 + buttonHeight + 50;
  int buttonY6 = buttonY5 + buttonHeight + 50;

  SDL_Texture* restartButtonTexture = SDL_CreateTextureFromSurface(ren, restartButton);
  SDL_Texture* solveButtonTexture = SDL_CreateTextureFromSurface(ren, solveButton);
  SDL_Texture* quitButtonTexture = SDL_CreateTextureFromSurface(ren, quitButton);
  SDL_Texture* undoButtonTexture = SDL_CreateTextureFromSurface(ren, undoButton);
  SDL_Texture* redoButtonTexture = SDL_CreateTextureFromSurface(ren, redoButton);
  SDL_Texture* helpButtonTexture = SDL_CreateTextureFromSurface(ren, helpButton);

  SDL_FreeSurface(restartButton);
  SDL_FreeSurface(solveButton);
  SDL_FreeSurface(quitButton);
  SDL_FreeSurface(undoButton);
  SDL_FreeSurface(redoButton);
  SDL_FreeSurface(helpButton);

  SDL_Rect buttonRect1 = { w - 25 - buttonWidth, buttonY1, buttonWidth, buttonHeight };
  SDL_Rect buttonRect2 = { w - 25 - buttonWidth, buttonY2, buttonWidth, buttonHeight };
  SDL_Rect buttonRect3 = { w - 25 - buttonWidth, buttonY3, buttonWidth, buttonHeight };

  // faire les 3 autres
  SDL_Rect buttonRect4 = { 25, buttonY1, buttonWidth, buttonHeight };
  SDL_Rect buttonRect5 = { 25, buttonY2, buttonWidth, buttonHeight };
  SDL_Rect buttonRect6 = { 25, buttonY3, buttonWidth, buttonHeight };

  SDL_Rect* buttonsRect = (SDL_Rect*)malloc(6 * sizeof(SDL_Rect));

  buttonsRect[0] = buttonRect1;
  buttonsRect[1] = buttonRect2;
  buttonsRect[2] = buttonRect3;
  buttonsRect[3] = buttonRect4;
  buttonsRect[4] = buttonRect5;
  buttonsRect[5] = buttonRect6;

  env->buttonsRect = buttonsRect;

  SDL_RenderCopy(ren, restartButtonTexture, NULL, &buttonRect1);
  SDL_RenderCopy(ren, solveButtonTexture, NULL, &buttonRect2);
  SDL_RenderCopy(ren, quitButtonTexture, NULL, &buttonRect3);
  SDL_RenderCopy(ren, undoButtonTexture, NULL, &buttonRect4);
  SDL_RenderCopy(ren, redoButtonTexture, NULL, &buttonRect5);
  SDL_RenderCopy(ren, helpButtonTexture, NULL, &buttonRect6);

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

        /*       case SDLK_r:
                // displays we are restarting the game
                game_restart(env->g);
                break;
        */
        /*       case SDLK_z:
                // displays undo
                game_undo(env->g);
                break;
        */
        /*       case SDLK_y:
                // displays redo
                game_redo(env->g);
                break;
        */
        /*
              case SDLK_s:
                // je sais pas si on la fait mais même merde
                // displays saving...
                game_save(env->g, 'takuzu_game_save.txt');
                break;
        */
    }
  }

  // mouse events //
  // on prend que les clics du left button ici //
  // il me faut des coordonnées pour les box des boutons et des cases (omg comment on va faire ça si la grille est muable en fx
  // des hauteurs largeurs !!!) donc ça sera du decoy pour le moment j'ai créé une fonction 'is_inside' qui prend x, y et les 4
  // boundaries
  else if (e->type == SDL_MOUSEBUTTONDOWN) {
    for (int i = 0; i < 6; i++) {
      int mouseX = e->button.x;
      int mouseY = e->button.y;
      if (mouseX >= env->buttonsRect[i].x && mouseX < env->buttonsRect[i].x + env->buttonsRect[i].w &&
          mouseY >= env->buttonsRect[i].y && mouseY < env->buttonsRect[i].y + env->buttonsRect[i].h) {
        if (i == 0)
          printf("restart!\n");
        else if (i == 1)
          printf("solve!\n");
        else if (i == 2)
          printf("quit!\n");
        else if (i == 3)
          printf("undo!\n");
        else if (i == 4)
          printf("redo!\n");
        else if (i == 5)
          printf("help!\n");
      }
    }
  }
  // else if (e->type == SDL_MOUSEBUTTONUP && e->button.button == SDL_BUTTON_LEFT) {
  /*       if (is_inside(e->button.x, e->button.y, decoyRestartX1, decoyRestartX2, decoyRestartY1, decoyRestartY2)){
          // displays we are restarting the game
          game_restart(env->g);
        }
  */
  /*       else if (is_inside(e->button.x, e->button.y, decoySolveX1, decoySolveX2, decoySolveY1, decoySolveY2)){
          // displays solution (if no solution, the game is unchanged)
          game_solve(env->g);
        }
  */
  /*       else if (is_inside(e->button.x, e->button.y, decoyQuitX1, decoyQuitX2, decoyQuitY1, decoyQuitY2)){
          // create a function that tells 'shame' and blocks the current game (can't place nor change anything)
          // wait some time then quits
          return true;
        }
  */
  /*       else if (is_inside(e->button.x, e->button.y, decoyUndoX1, decoyUndoX2, decoyUndoY1, decoyUndoY2)){
          // displays undo
          game_undo(env->g);
        }
  */
  /*       else if (is_inside(e->button.x, e->button.y, decoyRedoX1, decoyRedoX2, decoyRedoY1, decoyRedoY2)){
          // displays redo
          game_redo(env->g);
        }
  */
  /*       else if (is_inside(e->button.x, e->button.y, decoyHelpX1, decoyHelpX2, decoyHelpY1, decoyHelpY2)){
          // create a function that displays the help message
        }
  */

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
