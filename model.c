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

#define FONT "BukhariScript.ttf"
#define FONTSIZE 20

/* **************************************************************** */

struct Env_t {
  /* PUT YOUR VARIABLES HERE */
  // text displayed //
  SDL_Texture* text;
  // game textures //
  SDL_Texture* background;
  SDL_Texture* white;
  SDL_Texture* black;
  SDL_Texture* immutable_white;
  SDL_Texture* immutable_black;
  // button textures //
  SDL_Texture* title;
  SDL_Texture** buttonTexture;
  // arrays //
  SDL_Rect* buttonsRect;
  SDL_Rect** squares;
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
      x = OriginX + j * spacing + GridThickness;
      y = OriginY + i * spacing + GridThickness;
      SDL_Rect buttonRect3 = { x, y, spacing - GridThickness, spacing - GridThickness };
      env->squares[i][j] = buttonRect3;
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

  env->deltaTime += 0.2;
  env->deltaTime = fmod(env->deltaTime, 2 * PI);

  titleHeight = titleHeight / 5;
  titleWidth = titleWidth / 5;

  int xOffset = titleWidth / 2;
  int yOffset = titleHeight / 2 + 30 + (sin(env->deltaTime) * 5);

  SDL_Rect titlePlacement = { w / 2 - xOffset, h / 2 - ((env->nb_rows / 2 + 1) * spacing + yOffset), titleWidth, titleHeight };
  SDL_RenderCopy(ren, env->title, NULL, &titlePlacement);
}

void drawText(SDL_Renderer* ren, Env* env, int h, int w, int spacing)
{
  int textWidth;
  int textHeight;
  SDL_QueryTexture(env->text, NULL, NULL, &textWidth, &textHeight);
  SDL_Rect displayPlacement = { (w / 2 - textWidth / 2), (h / 2 - textHeight / 2 + ((env->nb_rows / 2 + 1) * spacing)),
                                textWidth, textHeight };
  SDL_RenderCopy(ren, env->text, NULL, &displayPlacement);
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
    env->g = game_new_empty_ext(10, 10, false, false);
    env->nb_cols = game_nb_cols(env->g);  // game_nb_cols(env->g);
    env->nb_rows = game_nb_rows(env->g);  // game_nb_rows(env->g);
  }

  // init array storing squares
  env->squares = (SDL_Rect**)malloc(game_nb_rows(env->g) * sizeof(SDL_Rect*));
  // to do : check pointer
  for (int i = 0; i < game_nb_rows(env->g); i++) {
    env->squares[i] = (SDL_Rect*)malloc(game_nb_cols(env->g) * sizeof(SDL_Rect));
    // to do : check pointer
  }

  // init game state textures
  SDL_Surface* blackSquare = IMG_Load("black.png");
  SDL_Surface* immutableBlackSquare = IMG_Load("immutableBlack.png");
  SDL_Surface* whiteSquare = IMG_Load("white.png");
  SDL_Surface* immutableWhiteSquare = IMG_Load("immutableWhite.png");

  if (!whiteSquare || !immutableWhiteSquare || !blackSquare || !immutableBlackSquare) {
    printf("Erreur de chargement de l'image ici : %s", SDL_GetError());
    return env;
  }

  // load game states in environment variables
  env->white = SDL_CreateTextureFromSurface(ren, whiteSquare);
  env->immutable_white = SDL_CreateTextureFromSurface(ren, immutableWhiteSquare);
  env->black = SDL_CreateTextureFromSurface(ren, blackSquare);
  env->immutable_black = SDL_CreateTextureFromSurface(ren, immutableBlackSquare);

  // free game state surfaces
  SDL_FreeSurface(whiteSquare);
  SDL_FreeSurface(immutableWhiteSquare);
  SDL_FreeSurface(blackSquare);
  SDL_FreeSurface(immutableBlackSquare);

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

  env->buttonTexture = (SDL_Texture**)malloc(6 * sizeof(SDL_Texture*));

  // loads buttons in environment variables
  env->buttonTexture[0] = SDL_CreateTextureFromSurface(ren, restartButton);
  env->buttonTexture[1] = SDL_CreateTextureFromSurface(ren, solveButton);
  env->buttonTexture[2] = SDL_CreateTextureFromSurface(ren, quitButton);
  env->buttonTexture[3] = SDL_CreateTextureFromSurface(ren, undoButton);
  env->buttonTexture[4] = SDL_CreateTextureFromSurface(ren, redoButton);
  env->buttonTexture[5] = SDL_CreateTextureFromSurface(ren, helpButton);

  // free button surfaces
  SDL_FreeSurface(restartButton);
  SDL_FreeSurface(solveButton);
  SDL_FreeSurface(quitButton);
  SDL_FreeSurface(undoButton);
  SDL_FreeSurface(redoButton);
  SDL_FreeSurface(helpButton);

  // init text texture using Arial font
  SDL_Color color = { 0xEF, 0x63, 0x51, 0xFF };  // blue color in RGBA
  TTF_Font* font = TTF_OpenFont(FONT, FONTSIZE);
  if (!font) {
    printf("erreur de chargement de la police TTF_OpenFont: %s\n", FONT);
    return env;
  }
  TTF_SetFontStyle(font, TTF_STYLE_NORMAL);  // TTF_STYLE_ITALIC | TTF_STYLE_NORMAL | TTF_STYLE_BOLD
  SDL_Surface* textSurface =
      TTF_RenderText_Blended(font, "Good morning World !", color);  // blended rendering for ultra nice text
  env->text = SDL_CreateTextureFromSurface(ren, textSurface);
  SDL_FreeSurface(textSurface);
  TTF_CloseFont(font);

  return env;
}

void displaySquares(SDL_Renderer* ren, Env* env)
{
  for (int j = 0; j < env->nb_cols; j++) {
    for (int i = 0; i < env->nb_rows; i++) {
      switch (game_get_square(env->g, i, j)) {
        case S_EMPTY:
          SDL_RenderCopy(ren, NULL, NULL, &env->squares[i][j]);
          break;
        case S_ONE:
          SDL_RenderCopy(ren, env->white, NULL, &env->squares[i][j]);
          break;
        case S_IMMUTABLE_ONE:
          SDL_RenderCopy(ren, env->immutable_white, NULL, &env->squares[i][j]);
          break;
        case S_ZERO:
          SDL_RenderCopy(ren, env->black, NULL, &env->squares[i][j]);
          break;
        case S_IMMUTABLE_ZERO:
          SDL_RenderCopy(ren, env->immutable_black, NULL, &env->squares[i][j]);
          break;
      }
      if (game_has_error(env->g, i, j)) {
        SDL_Surface* error = IMG_Load("error.png");
        SDL_Texture* errorTexture = SDL_CreateTextureFromSurface(ren, error);
        SDL_FreeSurface(error);
        SDL_RenderCopy(ren, errorTexture, NULL, &env->squares[i][j]);
      }
    }
  }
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
  ;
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
  SDL_RenderCopy(ren, env->buttonTexture[0], NULL, &env->buttonsRect[0]);
  SDL_RenderCopy(ren, env->buttonTexture[1], NULL, &env->buttonsRect[1]);
  SDL_RenderCopy(ren, env->buttonTexture[2], NULL, &env->buttonsRect[2]);
  SDL_RenderCopy(ren, env->buttonTexture[3], NULL, &env->buttonsRect[3]);
  SDL_RenderCopy(ren, env->buttonTexture[4], NULL, &env->buttonsRect[4]);
  SDL_RenderCopy(ren, env->buttonTexture[5], NULL, &env->buttonsRect[5]);

  displaySquares(ren, env);

  /*for (int i = 0; i < game_nb_rows(env->g); i++) {
    for (int j = 0; j < game_nb_cols(env->g); j++) {
      square s = game_get_square(env->g, i, j);
      if (s == S_EMPTY) SDL_RenderCopy(ren, NULL, NULL, &env->squares[i][j]);
      if (s == S_ZERO) SDL_RenderCopy(ren, blackSquareTexture, NULL, &env->squares[i][j]);
      if (s == S_ONE) SDL_RenderCopy(ren, whiteSquareTexture, NULL, &env->squares[i][j]);
      if (s == S_IMMUTABLE_ZERO) SDL_RenderCopy(ren, immutableBlackSquareTexture, NULL, &env->squares[i][j]);
      if (s == S_IMMUTABLE_ONE) SDL_RenderCopy(ren, immutableWhiteSquareTexture, NULL, &env->squares[i][j]);
    }
  }*/

  // render text texture
  drawText(ren, env, h, w, spacing);

  SDL_RenderPresent(ren);
}

/* **************************************************************** */

// helper process: IS_INSIDE ; i think we don't use it so we can delete it maybe
bool is_inside(int x, int y, int bound_left, int bound_right, int bound_up, int bound_down)
{
  return ((x <= bound_right && x >= bound_left) && (y <= bound_up && y >= bound_down));
}

// helper process: DISPLAY
/*
// DANS INIT

  // init text texture using Arial font
  SDL_Color color = {0, 0, 255, 255}; // blue color in RGBA
  TTF_Font* font = TTF_OpenFont(FONT, FONTSIZE);
  if (!font) ERROR("TTF_OpenFont: %s\n", FONT);
  TTF_SetFontStyle(font, TTF_STYLE_BOLD);                                   // TTF_STYLE_ITALIC | TTF_STYLE_NORMAL
  SDL_Surface* surf = TTF_RenderText_Blended(font, "Hello World!", color);  // blended rendering for ultra nice text
  env->text = SDL_CreateTextureFromSurface(ren, surf);
  SDL_FreeSurface(surf);
  TTF_CloseFont(font);

// DANS RENDER

  // render text texture
  SDL_Rect rect;
  SDL_QueryTexture(env->text, NULL, NULL, &rect.w, &rect.h);
  rect.x = w / 2 - rect.w / 2;
  rect.y = h / 2 - rect.h / 2;
  SDL_RenderCopy(ren, env->text, NULL, &rect);

*/
void display(SDL_Renderer* ren, Env* env, char* toDisplay)
{
  SDL_Color color = { 0xEF, 0x63, 0x51, 0xFF };  // blue color in RGBA
  TTF_Font* font = TTF_OpenFont(FONT, FONTSIZE);
  if (!font) {
    printf("erreur de chargement de la police TTF_OpenFont: %s\n", FONT);
    return;
  }
  TTF_SetFontStyle(font, TTF_STYLE_NORMAL);
  SDL_Surface* newTextSurface = TTF_RenderText_Blended(font, toDisplay, color);  // blended rendering for ultra nice text
  env->text = SDL_CreateTextureFromSurface(ren, newTextSurface);
  SDL_FreeSurface(newTextSurface);
  TTF_CloseFont(font);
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
        display(ren, env, "You quitting? what a shame !");
        // create a function that tells 'shame' and blocks the current game (can't place nor change anything)
        // wait some time then quits
        return true;
      case SDLK_h:
        printf("H was pressed\n");
        display(ren, env, "Pop-up opened to let you know the rules.");
        // create a function that displays the help message
        break;

      case SDLK_r:
        // displays we are restarting the game
        display(ren, env, "We are now restarting the game");
        game_restart(env->g);
        break;
      case SDLK_z:
        // displays undo
        display(ren, env, "undo");
        game_undo(env->g);
        break;

      case SDLK_y:
        // displays redo
        display(ren, env, "redo");
        game_redo(env->g);
        break;

      case SDLK_s:
        printf("saving...\n");
        // je sais pas si on la fait mais même merde
        // displays saving...
        display(ren, env, "Saving . . .");
        game_save(env->g, "takuzu_game_save.txt");
        break;
    }
  }

  // mouse events //
  // on prend que les clics du left button ici //

  else if (e->type == SDL_MOUSEBUTTONDOWN && e->button.button == SDL_BUTTON_LEFT) {
    for (int i = 0; i < 6; i++) {
      int mouseX = e->button.x;
      int mouseY = e->button.y;
      if (mouseX >= env->buttonsRect[i].x && mouseX < env->buttonsRect[i].x + env->buttonsRect[i].w &&
          mouseY >= env->buttonsRect[i].y && mouseY < env->buttonsRect[i].y + env->buttonsRect[i].h) {
        if (i == 0) {
          printf("restart!\n");
          display(ren, env, "We are now restarting the game");
          game_restart(env->g);
        }
        else if (i == 1) {
          printf("solve!\n");
          // displays solution (if no solution, the game is unchanged)
          display(ren, env, "Here is the solution !");
          game_solve(env->g);
        }
        else if (i == 2) {
          printf("quit!\n");
          // create a function that tells 'shame' and blocks the current game (can't place nor change anything)
          display(ren, env, "You quitting? what a shame !");
          // wait some time then quits
          // clean??
          return true;
        }
        else if (i == 3) {
          printf("undo!\n");
          // displays undo
          display(ren, env, "undo");
          game_undo(env->g);
        }
        else if (i == 4) {
          printf("redo!\n");
          // displays redo
          display(ren, env, "redo");
          game_redo(env->g);
        }
        else if (i == 5) {
          printf("help!\n");
          display(ren, env, "Pop-up opened to let you know the rules.");
          // create a function that displays the help message
        }
      }
    }

    int mouseX = e->button.x;
    int mouseY = e->button.y;
    for (int i = 0; i < env->nb_rows; i++) {
      for (int j = 0; j < env->nb_cols; j++) {
        if (mouseX >= env->squares[i][j].x && mouseX < env->squares[i][j].x + env->squares[i][j].w &&
            mouseY >= env->squares[i][j].y && mouseY < env->squares[i][j].y + env->squares[i][j].h) {
          if (e->button.clicks == 1) {  // un seul clic sur left button
            // là le souci si on play sur un immutable ça abort... again faut que je capte comment récup le i,j

            if (game_is_immutable(env->g, i, j)) {
              // displays can't play on immutable
              display(ren, env, "Can't play on immutable square. Press 'help' button or H-key to show the helper.");
              printf("hi\n");
            }
            else {
              if (game_get_square(env->g, i, j) == S_EMPTY) {
                display(ren, env, "Playing a white square.");
                game_play_move(env->g, i, j, S_ZERO);
                return false;
              }
              if (game_get_square(env->g, i, j) == S_ZERO) {
                display(ren, env, "Playing a black square.");
                game_play_move(env->g, i, j, S_ONE);
                return false;
              }
              if (game_get_square(env->g, i, j) == S_ONE) {
                display(ren, env, "Playing an empty square.");
                game_play_move(env->g, i, j, S_EMPTY);
                return false;
              }
            }
          }
        }
      }
    }
  }
  // à voir où on met ça
  /*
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
   */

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

  SDL_DestroyTexture(env->text);

  // tous les SDL_FreeSurface() sont dans render

  game_delete(env->g);

  free(env->buttonsRect);

  free(env);
}

/* **************************************************************** */
