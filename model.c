#include "model.h"

#include <SDL.h>
#include <SDL_image.h>  // required to load transparent texture from PNG
#include <SDL_ttf.h>    // required to use TTF fonts
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

//#include "SDL2/SDL_image.h"  // je l'ai rajouté pour pouvoir mettre des .jpg et autres (pas que bmp)
#include "game.h"
#include "game_aux.h"
#include "game_ext.h"
#include "game_tools.h"

#define PI 3.14159265358979323846
#define SPRINKELSNB 30

#define FONT "BukhariScript.ttf"
#define FONTSIZETEXT 22
#define FONTSIZECAT 17

/****************************************************************************************/
struct Env_t {
  // text displayed //
  SDL_Texture* text;
  SDL_Texture* cat;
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
  double deltaTime;
  // game info //
  game g;
  game initialGame;
  int nb_cols, nb_rows;

  // End Game //
  SDL_Texture** sprinkleTexture;
  SDL_Rect* sprinkleRect;
  int* Fallspeed;
  bool wasSolved;
};

/****************************************************************************************/
/*********************************** HELPER FUNCTIONS ***********************************/
/****************************************************************************************/

float c_lerp(float a, float b, float t) { return a + t * (b - a); }

void squares(SDL_Renderer* ren, Env* env, int height, int width, int spacing, int GridThickness)
{
  int OriginX, OriginY;
  // define the coordinates of the top left corner of the grid
  OriginX = (height / 2) - (env->nb_cols / 2) * spacing - GridThickness / 2;
  OriginY = (width / 2) - (env->nb_rows / 2) * spacing - GridThickness / 2;

  // finds the rectangles corresponding to each case and put it in the array of rectangles (env->squares)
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

  int titleIsOk = SDL_QueryTexture(env->title, NULL, NULL, &titleWidth, &titleHeight);
  if(titleIsOk==-1){  // check it the text texture has been loaded
    printf("erreur de chargement de la texture \n");
    return;
  }

  env->deltaTime += 0.2;
  env->deltaTime = fmod(env->deltaTime, 2 * PI);

  titleHeight = titleHeight / 5;
  titleWidth = titleWidth / 5;

  int xOffset = titleWidth / 2;
  int yOffset = titleHeight / 2 + 30 + (sin(env->deltaTime) * 5);

  SDL_Rect titlePlacement = { w / 2 - xOffset, h / 2 - ((env->nb_rows / 2 + 1) * spacing + yOffset), titleWidth, titleHeight };
  SDL_RenderCopy(ren, env->title, NULL, &titlePlacement);
}

void drawText(SDL_Renderer* ren, Env* env, int h, int w, int spacing)  // draws specific text under the grid
{
  int textWidth;
  int textHeight;
  int textisok = SDL_QueryTexture(env->text, NULL, NULL, &textWidth, &textHeight);
  if (textisok == -1) {  // check it the text texture has been loaded
    printf("erreur de chargement de la texture \n");
    return;
  }
  // positions the rectangle containing the text we want to display
  SDL_Rect displayPlacement = { (w / 2 - textWidth / 2), (h / 2 - textHeight / 2 + 15 + ((env->nb_rows / 2 + 1) * spacing)),
                                textWidth, textHeight };
  // renders the text
  SDL_RenderCopy(ren, env->text, NULL, &displayPlacement);
}

void drawCat(SDL_Renderer* ren, Env* env, int h, int w, int spacing)  // renders the cute cat on top of the grid    ̳ ៱˳_˳៱ ̳ ∫
{
  int textWidth;
  int textHeight;
  int textisok = SDL_QueryTexture(env->cat, NULL, NULL, &textWidth, &textHeight);
  if (textisok == -1) {  // check it the text texture has been loaded
    printf("erreur de chargement de la texture \n");
    return;
  }
  // positions the rectangle containing the cute cat we want to display    /ᐠ_ ꞈ _ᐟ\*ᵖᵘʳʳ*
  SDL_Rect displayPlacement = { (w / 2 - textWidth / 2), (h / 2 - textHeight / 2 + 48 - ((env->nb_rows / 2 + 1) * spacing)),
                                textWidth, textHeight };
  // renders the cat
  SDL_RenderCopy(ren, env->cat, NULL, &displayPlacement);
}

void displayCat(SDL_Renderer* ren, Env* env, char* newcat)  // changes the cat texture so that youcan see different cuties
{
  // sets text attributes : color, size, font
  SDL_Color color = { 0xEF, 0x63, 0x51, 0xFF };
  TTF_Font* font2 = TTF_OpenFont("Starborn.ttf", FONTSIZECAT);
  if (!font2) {
    printf("erreur de chargement de la police TTF_OpenFont: Starborn.ttf\n");
    return;
  }
  TTF_SetFontStyle(font2, TTF_STYLE_NORMAL);  // TTF_STYLE_ITALIC | TTF_STYLE_NORMAL | TTF_STYLE_BOLD
  SDL_Surface* catSurface = TTF_RenderText_Blended_Wrapped(font2, newcat, color, 600);
  // sets the new text texture into the environment
  env->cat = SDL_CreateTextureFromSurface(ren, catSurface);
  SDL_FreeSurface(catSurface);
  TTF_CloseFont(font2);
}

void display(
    SDL_Renderer* ren, Env* env,
    char* toDisplay)  // changes the text texture in the environment so that we can render specific text when we need it
{
  // sets text attributes : color, size, font
  SDL_Color color = { 0xEF, 0x63, 0x51, 0xFF };
  TTF_Font* font = TTF_OpenFont(FONT, FONTSIZETEXT);
  if (!font) {
    printf("erreur de chargement de la police TTF_OpenFont: %s\n", FONT);
    return;
  }
  TTF_SetFontStyle(font, TTF_STYLE_NORMAL);
  SDL_Surface* newTextSurface = TTF_RenderText_Blended_Wrapped(font, toDisplay, color, 600);
  // sets the new text texture into the environment
  env->text = SDL_CreateTextureFromSurface(ren, newTextSurface);
  SDL_FreeSurface(newTextSurface);
  TTF_CloseFont(font);
}


void displaySquares(SDL_Renderer* ren, Env* env)
{
  // goes through each square of the game and display it depending on its value
  for (int j = 0; j < env->nb_cols; j++) {
    for (int i = 0; i < env->nb_rows; i++) {
      switch (game_get_square(env->g, i, j)) {
        case S_EMPTY:
          SDL_RenderCopy(ren, NULL, NULL, &env->squares[i][j]);
          break;
        case S_ONE:
          SDL_RenderCopy(ren, env->black, NULL, &env->squares[i][j]);
          break;
        case S_IMMUTABLE_ONE:
          SDL_RenderCopy(ren, env->immutable_black, NULL, &env->squares[i][j]);
          break;
        case S_ZERO:
          SDL_RenderCopy(ren, env->white, NULL, &env->squares[i][j]);
          break;
        case S_IMMUTABLE_ZERO:
          SDL_RenderCopy(ren, env->immutable_white, NULL, &env->squares[i][j]);
          break;
      }
      // check if the square has an error, if yes then we put another texture on top ( a !)
      if (game_has_error(env->g, i, j)) {
        SDL_Surface* error = IMG_Load("error.png");
        SDL_Texture* errorTexture = SDL_CreateTextureFromSurface(ren, error);
        SDL_FreeSurface(error);
        SDL_RenderCopy(ren, errorTexture, NULL, &env->squares[i][j]);
        displayCat(ren, env, "/\'. .\'\\");
      }
      if (game_is_over(env->g)){
        displayCat(ren, env, "^._.^=");
        display(ren, env, "You won! Congratulations!");
      }
    }
  }
}

void initSprinkles(SDL_Renderer* ren, Env* env, int h, int w)
{
    env->sprinkleTexture = (SDL_Texture**)malloc(sizeof(SDL_Texture*)*SPRINKELSNB);
    env->sprinkleRect = (SDL_Rect*)malloc(sizeof(SDL_Rect)*SPRINKELSNB);
    env->Fallspeed = (int*)malloc(sizeof(int)*SPRINKELSNB);

    for(int i=0; i<SPRINKELSNB; i++)
    {
        SDL_Surface* newSprinkleSurface =rand()%2 ? IMG_Load("white.png") : IMG_Load("black.png");
        SDL_Texture* newSprinkleSpr = SDL_CreateTextureFromSurface(ren, newSprinkleSurface);
        SDL_FreeSurface(newSprinkleSurface);
        SDL_Rect sprinklePlacement = {rand()%w,0,5,5};

        env->sprinkleTexture[i] = newSprinkleSpr;
        env->sprinkleRect[i] = sprinklePlacement;
        env->Fallspeed[i] = rand()%10+1;
    }
}

void DrawSprinkles(SDL_Renderer* ren, Env* env, int h, int w)
{
    for(int i=0; i<SPRINKELSNB; i++)
    {
        env->sprinkleRect[i].y += env->Fallspeed[i];
        env->Fallspeed[i]+=0.5;
        SDL_RenderCopy(ren, env->sprinkleTexture[i], NULL, &env->sprinkleRect[i]);
    }
}

void freeSprinkles(Env* env)
{
  if (env->sprinkleTexture != NULL) {
    for (int i = 0; i < SPRINKELSNB; i++) {
      SDL_DestroyTexture(env->sprinkleTexture[i]);
    }
  }
  free(env->sprinkleTexture);

  free(env->sprinkleRect);

  free(env->Fallspeed);
}

/****************************************************************************************/
/************************************ MAIN FUNCTIONS ************************************/
/****************************************************************************************/

Env* init(SDL_Window* win, SDL_Renderer* ren, int argc, char* argv[])
{
  // initialisation of the structure
  Env* env = malloc(sizeof(struct Env_t));

  // initialisation of the title
  SDL_Surface* titleSurface = IMG_Load("takuzuLogo.png");
  env->title = SDL_CreateTextureFromSurface(ren, titleSurface);
  SDL_FreeSurface(titleSurface);

  env->deltaTime = 0;

  // info displayed in the terminal
  PRINT("Click on a tile to change it's value, use the side buttons to your liking\n");
  PRINT("Press ESC to quit. Enjoy this SDL2 sample!\n");

  // set the initial window size
  SDL_SetWindowSize(win, 960, 940);
  // get current window size
  int w, h;
  SDL_GetWindowSize(win, &w, &h);

  // initialisation of the game infos
  if (argc > 1) {  // if a file of a game is passed as an argument, we load it
    env->g = game_load(argv[1]);
    env->nb_cols = game_nb_cols(env->g);
    env->nb_rows = game_nb_rows(env->g);
  }
  else {  // if not, we use a default game
    // env->g = game_new_empty_ext(6, 6, true, true);
    env->g = game_default();
    env->nb_cols = game_nb_cols(env->g);
    env->nb_rows = game_nb_rows(env->g);
  }
  // we put a copy of the game at its initial stage (to use it later when we want to solve it)
  env->initialGame = game_copy(env->g);

  // initialisation of the array storing the squares
  env->squares = (SDL_Rect**)malloc(game_nb_rows(env->g) * sizeof(SDL_Rect*));
  if (env->squares == NULL) {
    printf("Erreur : %s", SDL_GetError());
    return env;
  }
  for (int i = 0; i < game_nb_rows(env->g); i++) {
    env->squares[i] = (SDL_Rect*)malloc(game_nb_cols(env->g) * sizeof(SDL_Rect));
    if (env->squares[i] == NULL) {
      printf("Erreur : %s", SDL_GetError());
      return env;
    }
  }

  // initalisation of the game state textures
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

  //initialisation of the sprinkle list
  initSprinkles(ren,env,h,w);
  env->wasSolved = false;

  // initialisation of the array storing the rectangles that hold the buttons
  env->buttonsRect = (SDL_Rect*)malloc(6 * sizeof(SDL_Rect));

  // initalisation of the buttonTexture array
  env->buttonTexture = (SDL_Texture**)malloc(6 * sizeof(SDL_Texture*));
  if (env->buttonTexture == NULL) {
    printf("Erreur : %s", SDL_GetError());
    return env;
  }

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

  // initialisation of the text texture using our font
  // sets text attributes : color, size, font
  // this inital text (will appear at the beginning of the game, and replaced after any interaction)
  SDL_Color color = { 0xEF, 0x63, 0x51, 0xFF };
  TTF_Font* font = TTF_OpenFont(FONT, FONTSIZETEXT);
  if (!font) {
    printf("erreur de chargement de la police TTF_OpenFont: %s\n", FONT);
    return env;
  }
  TTF_SetFontStyle(font, TTF_STYLE_NORMAL);
  SDL_Surface* newTextSurface =
      TTF_RenderText_Blended_Wrapped(font, "Welcome player , hope you enjoy this Takuzu game !", color, 600);
  // sets the new text texture into the environment
  env->text = SDL_CreateTextureFromSurface(ren, newTextSurface);
  SDL_FreeSurface(newTextSurface);
  TTF_CloseFont(font);

  // this is the cute cat you will see lying on top of the grid
  TTF_Font* font2 = TTF_OpenFont("Starborn.ttf", FONTSIZECAT);
  if (!font2) {
    printf("erreur de chargement de la police TTF_OpenFont: Starborn.ttf\n");
    return env;
  }
  TTF_SetFontStyle(font2, TTF_STYLE_NORMAL);  // TTF_STYLE_ITALIC | TTF_STYLE_NORMAL | TTF_STYLE_BOLD
  SDL_Surface* textSurface = TTF_RenderText_Blended_Wrapped(font2, "^._.^=", color, 600);
  env->cat = SDL_CreateTextureFromSurface(ren, textSurface);
  SDL_FreeSurface(textSurface);
  TTF_CloseFont(font2);
  // our environnement is fully initialized
  return env;
}

/****************************************************************************************/

void render(SDL_Window* win, SDL_Renderer* ren, Env* env)
{
  // get current window size
  int spacing = 60;
  int GridThickness = 5;
  int w, h;
  SDL_GetWindowSize(win, &w, &h);

  // initialisation of the color background
  SDL_SetRenderDrawColor(ren, 253, 217, 189, 255);
  SDL_RenderClear(ren);

  // initialisation of the grid
  drawGridLines(ren, env, h, w, spacing, GridThickness);
  drawTitle(ren, env, h, w, spacing, GridThickness);

  squares(ren, env, w, h, spacing, GridThickness);

  // initialisation of button textures
  SDL_Surface* restartButton = IMG_Load("restartButton.png");

  // resizing the button surfaces (every button has the same width and height)
  int buttonWidth = restartButton->w / 15;
  int buttonHeight = restartButton->h / 15;

  // compute the coordinates of the buttons depending on height of the window
  int buttonY1 = (h - buttonHeight * 3 - 25 * 2) / 2;
  int buttonY2 = buttonY1 + buttonHeight + 25;
  int buttonY3 = buttonY2 + buttonHeight + 25;

  // compute the rectangles holding the buttons and putting it in the array
  int endGrid;
  endGrid = env->originX + env->nb_cols * spacing;
  SDL_Rect buttonsRect1 = { endGrid + (w - endGrid - buttonWidth) / 2, buttonY1, buttonWidth, buttonHeight };
  SDL_Rect buttonsRect2 = { endGrid + (w - endGrid - buttonWidth) / 2, buttonY2, buttonWidth, buttonHeight };
  SDL_Rect buttonsRect3 = { endGrid + (w - endGrid - buttonWidth) / 2, buttonY3, buttonWidth, buttonHeight };
  SDL_Rect buttonsRect4 = { (env->originX - buttonWidth) / 2, buttonY1, buttonWidth, buttonHeight };
  SDL_Rect buttonsRect5 = { (env->originX - buttonWidth) / 2, buttonY2, buttonWidth, buttonHeight };
  SDL_Rect buttonsRect6 = { (env->originX - buttonWidth) / 2, buttonY3, buttonWidth, buttonHeight };
  env->buttonsRect[0] = buttonsRect1;
  env->buttonsRect[1] = buttonsRect2;
  env->buttonsRect[2] = buttonsRect3;
  env->buttonsRect[3] = buttonsRect4;
  env->buttonsRect[4] = buttonsRect5;
  env->buttonsRect[5] = buttonsRect6;
  // free button surface
  SDL_FreeSurface(restartButton);

  // render buttons
  SDL_RenderCopy(ren, env->buttonTexture[0], NULL, &env->buttonsRect[0]);
  SDL_RenderCopy(ren, env->buttonTexture[1], NULL, &env->buttonsRect[1]);
  SDL_RenderCopy(ren, env->buttonTexture[2], NULL, &env->buttonsRect[2]);
  SDL_RenderCopy(ren, env->buttonTexture[3], NULL, &env->buttonsRect[3]);
  SDL_RenderCopy(ren, env->buttonTexture[4], NULL, &env->buttonsRect[4]);
  SDL_RenderCopy(ren, env->buttonTexture[5], NULL, &env->buttonsRect[5]);

  // display the squares
  displaySquares(ren, env);

  // render text texture
  drawText(ren, env, h, w, spacing);
  // render cat texture
  drawCat(ren, env, h, w, spacing);

  //rendering sprinkles
  if(game_is_over(env->g))
  {
    DrawSprinkles(ren,env,h,w);
    env->wasSolved = true;
  }
  else if(env->wasSolved)
  {
    freeSprinkles(env);
    initSprinkles(ren, env, h, w);
  }
}

/****************************************************************************************/

bool process(SDL_Window* win, SDL_Renderer* ren, Env* env, SDL_Event* e)
{
  // get window size
  int w, h;
  SDL_GetWindowSize(win, &w, &h);

  // generic events
  if (e->type == SDL_QUIT) {
    return true;
  }

  // keyboard events
  else if (e->type == SDL_KEYUP) {
    switch (e->key.keysym.sym) {
      // quit
      case SDLK_q:
        display(ren, env, "You quitting? What a shame !");
        displayCat(ren, env, "/\'. .\'\\");
        return true;
      // help
      case SDLK_h:
        display(ren, env,
                "To change the state of a tile , click on it :)\n- Q : Quit        - H : Display help\n- R : Restart    - Z : "
                "Undo\n- Y : Redo      - S : Save the game");
        displayCat(ren, env, "(=^-.-^=)");
        break;
      // restart
      case SDLK_r:
        display(ren, env, "We are now restarting the game ");
        displayCat(ren, env, "<(-X-)>");
        game_restart(env->g);
        env->initialGame = game_copy(env->g);
        freeSprinkles(env);
        initSprinkles(ren, env, h, w);
        break;
      // undo
      case SDLK_z:
        display(ren, env, "Undo");
        displayCat(ren, env, "~=<(-.-)>");
        game_undo(env->g);
        break;
      // redo
      case SDLK_y:
        display(ren, env, "Redo");
        displayCat(ren, env, "\\(^..^=)~");
        game_redo(env->g);
        break;
      // save
      case SDLK_s:
        display(ren, env,
                "Saving . . .  You will find the save in the build folder under the name ' takuzu _ game _ save . txt '");
        displayCat(ren, env, "^._.^=");
        game_save(env->g, "takuzu_game_save.txt");
        break;
    }
  }

  // mouse events (we only take into consideration left clic here)
  else if (e->type == SDL_MOUSEBUTTONDOWN && e->button.button == SDL_BUTTON_LEFT) {
    for (int i = 0; i < 6; i++) {
      int mouseX = e->button.x;
      int mouseY = e->button.y;
      // check if and which button is clicked on
      if (mouseX >= env->buttonsRect[i].x && mouseX < env->buttonsRect[i].x + env->buttonsRect[i].w &&
          mouseY >= env->buttonsRect[i].y && mouseY < env->buttonsRect[i].y + env->buttonsRect[i].h) {
        // restart
        if (i == 0) {
          display(ren, env, "We are now restarting the game");
          displayCat(ren, env, "<(-X-)>");
          game_restart(env->g);
          env->initialGame = game_copy(env->g);
          freeSprinkles(env);
          initSprinkles(ren, env, h, w);
        }
        // solve
        else if (i == 1) {
          display(ren, env, "Here is the solution !");
          displayCat(ren, env, "^._.^=");
          game_solve(env->initialGame);
          env->g = game_copy(env->initialGame);
        }
        // quit
        else if (i == 2) {
          display(ren, env, "You quitting? What a shame !");
          displayCat(ren, env, "/\'. .\'\\");
          return true;
        }
        // undo
        else if (i == 3) {
          display(ren, env, "Undo");
          displayCat(ren, env, "~=<(-.-)>");
          game_undo(env->g);
        }
        // redo
        else if (i == 4) {
          display(ren, env, "Redo");
          displayCat(ren, env, "\\(^..^=)~");
          game_redo(env->g);
        }
        // help
        else if (i == 5) {
          display(
              ren, env,
              "To change the state of a tile , click on it :)\n- Q : Quit        - H : Display help\n- R : Restart    - Z : "
              "Undo\n- Y : Redo      - S : Save the game");
          displayCat(ren, env, "(=^-.-^=)");
        }
      }
    }

    int mouseX = e->button.x;
    int mouseY = e->button.y;
    for (int i = 0; i < env->nb_rows; i++) {
      for (int j = 0; j < env->nb_cols; j++) {
        // check which case of the square is clicked on
        if (mouseX >= env->squares[i][j].x && mouseX < env->squares[i][j].x + env->squares[i][j].w &&
            mouseY >= env->squares[i][j].y && mouseY < env->squares[i][j].y + env->squares[i][j].h) {
          if (e->button.clicks == 1) {  // one click only

            if (game_is_immutable(env->g, i, j)) {
              display(ren, env, "Can't play on immutable square . Press 'help' button or H-key to show the helper ");
              displayCat(ren, env, "/\'. .\'\\");
            }
            else {
              // if the square that was clicked on is empty, then we put a white square
              if (game_get_square(env->g, i, j) == S_EMPTY) {
                display(ren, env, "Playing a white square");
                displayCat(ren, env, "~(=^..^)_o");
                game_play_move(env->g, i, j, S_ZERO);
                return false;
              }
              // if the square that was clicked on is white, then we put a black square
              if (game_get_square(env->g, i, j) == S_ZERO) {
                display(ren, env, "Playing a black square");
                displayCat(ren, env, "~(=^..^)_o");
                game_play_move(env->g, i, j, S_ONE);
                return false;
              }
              // if the square that was clicked on is black, then we put an empty square
              if (game_get_square(env->g, i, j) == S_ONE) {
                display(ren, env, "Playing an empty square");
                displayCat(ren, env, "~(=^..^)_o");
                game_play_move(env->g, i, j, S_EMPTY);
                return false;
              }
            }
          }
        }
      }
    }
  }

  return false;
}

/****************************************************************************************/

void clean(SDL_Window* win, SDL_Renderer* ren, Env* env)
{
  // text displayed //
  SDL_DestroyTexture(env->text);
  SDL_DestroyTexture(env->cat);

  // game textures //
  SDL_DestroyTexture(env->title);
  SDL_DestroyTexture(env->background);
  SDL_DestroyTexture(env->white);
  SDL_DestroyTexture(env->black);
  SDL_DestroyTexture(env->immutable_white);
  SDL_DestroyTexture(env->immutable_black);

  // button textures //
  if (env->buttonTexture != NULL) {
    for (int i = 0; i < 6; i++) {
      SDL_DestroyTexture(env->buttonTexture[i]);
    }
  }
  free(env->buttonTexture);

  // arrays //
  if (env->squares != NULL) {
    for (int i = 0; i < env->nb_rows; i++) {
      free(env->squares[i]);
    }
  }
  free(env->squares);

  // game info //
  game_delete(env->g);
  game_delete(env->initialGame);

  // structure //
  free(env);

  // sprinkles //
  freeSprinkles(env);
}

/****************************************************************************************/
/****************************************************************************************/