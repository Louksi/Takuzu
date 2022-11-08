#define __USE_GNU
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"



// ********** ASSERT **********
#define ASSERT(expr)                                                                  \
  do                                                                                  \
  {                                                                                   \
    if ((expr) == 0)                                                                  \
    {                                                                                 \
      fprintf(stderr, "[%s:%d] Assertion '%s' failed!\n", __FILE__, __LINE__, #expr); \
      abort();                                                                        \
    }                                                                                 \
  } while (0)





/* ********** TEST DUMMY ********** */

bool test_dummy(){
  return 1;
}


//********** TEST GET NUMBER **********

bool test_game_get_number(){
  game gtest= game_default();                                                                                                                               // creates a new default game
  ASSERT(gtest);

  square play= S_ZERO;                                                                                                                                      // plays a ZERO square in (0,0)
  uint x= 0, y= 0;
  game_play_move(gtest, y, x, play);

  int answr= game_get_number(gtest, y, x);                                                                                                                  // checks the number of the (0,0) square : 0 here

  if (answr!= 0){
    game_delete(gtest);
    return EXIT_FAILURE;
  }

  game_delete(gtest);                                                                                                                                       // deletes the created game
  return EXIT_SUCCESS;
}



//********** TEST GET NEXT SQUARE **********

bool test_game_get_next_square(){
  game gtest= game_default();                                                                                                                                 // creates a new default game
  ASSERT(gtest);

  uint x= 0, y= 0;                                                                                                                                            // plays a ZERO square in (0,0)
  direction dir= DOWN;
  square play= S_ZERO;
  int dist= 0;
  game_set_square(gtest, y+dist, x, play);

  if (game_get_next_square(gtest, y, x, dir, dist)!= game_get_square(gtest, y+dist, x)){    // checks if the output of get_next_square corresponds to the output of the right get_square
    game_delete(gtest);
    return EXIT_FAILURE;
  }


  play= S_ONE;                                                                                                                                                // plays a ONE square in (0,0)
  game_set_square(gtest, y+dist, x, play);

  if (game_get_next_square(gtest, y, x, dir, dist)!= game_get_square(gtest, y+dist, x)){    // checks if the output of the 2 functions corresponds
    game_delete(gtest);
    return EXIT_FAILURE;
  }


  play= S_EMPTY;                                                                                                                                              // plays a EMPTY square in (0,0)
  game_set_square(gtest, y+dist, y, play);

  if (game_get_next_square(gtest, y, x, dir, dist)!= game_get_square(gtest, y+dist, x)){    // checks if the output of the 2 functions corresponds
    game_delete(gtest);
    return EXIT_FAILURE;
  }


  dir= UP;                                                                                                                                                    // changes the direction to UP
  dist= 1;                                                                                                                                                    //    and the distance to 1

  if (game_get_next_square(gtest, y, x, dir, dist)!= -1){                                                                                                     // checks if the function returns an error
    game_delete(gtest);
    return EXIT_FAILURE;
  }

  dir= DOWN;                                                                                                                                                  // changes the direction to DOWN
  uint yout= DEFAULT_SIZE-1;                                                                                                                                  //    and the y coordinate to the highest possible

  if (game_get_next_square(gtest, yout, x, dir, dist)!= -1){                                                                                                  // checks if the function returns an error
    game_delete(gtest);
    return EXIT_FAILURE;
  }

  game_delete(gtest);
  return EXIT_SUCCESS;
}



//********** TEST GET NEXT NUMBER **********

bool test_game_get_next_number(){
  game gtest= game_default();                                                                                                                                 // creates a new default game
  ASSERT(gtest);

  uint x= 0, y= 0;                                                                                                                                            // plays a ZERO square in (0,0)
  direction dir= DOWN;
  square play= S_ZERO;
  int dist= 0;
  game_play_move(gtest, y+dist, x, play);

  if (game_get_next_number(gtest, y, x, dir, dist)!= game_get_number(gtest, y+dist, x)){    // checks if the output of the 2 functions corresponds
    game_delete(gtest);
    return EXIT_FAILURE;
  }


  play= S_ONE;                                                                                                                                                // plays a ONE square in (0,0)
  game_play_move(gtest, y+dist, x, play);

  if (game_get_next_number(gtest, y, x, dir, dist)!= game_get_number(gtest, y+dist, x)){    // checks if the output of the 2 functions corresponds
    game_delete(gtest);
    return EXIT_FAILURE;
  }


  play= S_EMPTY;                                                                                                                                              // plays an EMPTY square in (0,0)
  game_play_move(gtest, y+dist, x, play);

  if (game_get_next_number(gtest, y, x, dir, dist)!= -1){                                                                                                     // checks if the function returns an error
    game_delete(gtest);
    return EXIT_FAILURE;
  }


  dir= UP;                                                                                                                                                    // changes the direction to UP
  dist= 1;                                                                                                                                                    //     and the distance to 1

  if (game_get_next_number(gtest, y, x, dir, dist)!= -1){                                                                                                     // checks if the function returns an error
    game_delete(gtest);
    return EXIT_FAILURE;
  }

  dir= DOWN;                                                                                                                                                  // changes the direction to DOWN
  uint yout= DEFAULT_SIZE-1;                                                                                                                                  //    and the y coordinate to the highest possible

  if (game_get_next_number(gtest, yout, x, dir, dist)!= -1){                                                                                                  // checks if the function returns an error
    game_delete(gtest);
    return EXIT_FAILURE;
  }


  game_delete(gtest);
  return EXIT_SUCCESS;
}



//********** TEST IS EMPTY **********

bool test_game_is_empty(){
  game gtest= game_default();                                                                                                                                 // creates a new default game
  ASSERT(gtest);

  uint x=0, y=0;                                                                                                                                              // sets an EMPTY square in (0,0)
  square play= S_EMPTY;
  game_set_square(gtest, y, x, play);

  bool answr= game_is_empty(gtest, y, x);                                                                                                                     // checks if the given square is empty or not : TRUE here

  if (answr== false){
    game_delete(gtest);
    return EXIT_FAILURE;
  }

  play= S_ONE;                                                                                                                                                // sets a ONE square in (0,0)
  game_set_square(gtest, y, x, play);

  bool answr2= game_is_empty(gtest, y, x);                                                                                                                    // checks if the given square is empty or not : FALSE here

  game_delete(gtest);

  if (answr2== true){
    game_delete(gtest);
    return EXIT_FAILURE;
  }

  game_delete(gtest);
  return EXIT_SUCCESS;
}



//********** TEST IS IMMUTABLE **********

bool test_game_is_immutable(){
  game gtest= game_default();                                                                                                                                 // creates a new default game
  ASSERT(gtest);

  uint x=0, y=2;

  bool answr= game_is_immutable(gtest, y, x);                                                                                                                 // checks if the given square is immutable or not : TRUE here
  if (answr== false){
    game_delete(gtest);
    return EXIT_FAILURE;
  }

  y=0;                                                                                                                                                        // sets the y coordinate to 0

  bool answr2= game_is_immutable(gtest, y, x);                                                                                                                // checks if the given square is immutable or not : FALSE here

  if (answr2== true){
    game_delete(gtest);
    return EXIT_FAILURE;
  }


  game_delete(gtest);
  return EXIT_SUCCESS;

}



//********** TEST HAS ERROR **********

bool test_game_has_error(){
  game gtest= game_default();                                                                                                                                 // creates a new default game
  ASSERT(gtest);

  uint x=1, y=1;                                                                                                                                              // plays a ZERO move in (1,1)
  square play= S_ZERO;
  game_play_move(gtest, y, x, play);


  int answr= game_has_error(gtest, y, x);                                                                                                                     // checks if the given square is correct or an error : 0 here


  if (answr!= 0){
    game_delete(gtest);
    return EXIT_SUCCESS;
  }

  game_delete(gtest);
  return EXIT_FAILURE;

}



//********** TEST CHECK MOVE **********

bool test_game_check_move(){
  game gtest= game_default();                                                                                                                                 // creates a new default game
  ASSERT(gtest);

  uint x=4, y=1;                                                                                                                                              // plays a ZERO square in (4,1)
  square play= S_ZERO;
  game_play_move(gtest, y, x, play);

  bool answr= game_check_move(gtest, y, x, play);                                                                                                             // checks if the move is playable or not : TRUE here

  if (answr!= true){
    game_delete(gtest);
    return EXIT_FAILURE;
  }


  x= 5, y= 5;                                                                                                                                                 // changes the coordinates to (5,5)

  bool answr2= game_check_move(gtest, y, x, play);                                                                                                            // checks if the move is playable or not : FALSE here because immutable square

  game_delete(gtest);

  if (answr2!= false){
    return EXIT_FAILURE;
  }


  return EXIT_SUCCESS;

}




// ********** USAGE **********

void usage(int argc, char *argv[]){
  fprintf(stderr, "Usage: %s <testname> [<...>]\n", argv[0]);
  exit(EXIT_FAILURE);
}



// ********** MAIN ROUTINE **********
int main(int argc, char *argv[])
{
  if (argc != 2)
    usage(argc, argv);

  // start test
  fprintf(stderr, "=> Start test \"%s\"\n", argv[1]);

  bool ok= false;

  if (strcmp("dummy", argv[1]) == 0){
    ok= test_dummy();
  }


  else if (strcmp("game_get_number", argv[1]) == 0){
    ok= test_game_get_number();
  }


  else if (strcmp("game_get_next_square", argv[1]) == 0){
    ok= test_game_get_next_square();
  }

  else if (strcmp("game_get_next_number", argv[1]) == 0){
    ok= test_game_get_next_number();
  }


  else if (strcmp("game_is_empty", argv[1]) == 0){
    ok= test_game_is_empty();
  }


  else if (strcmp("game_is_immutable", argv[1]) == 0){
    ok= test_game_is_immutable();
  }


  else if (strcmp("game_has_error", argv[1]) == 0){
    ok= test_game_has_error();
  }

  else if (strcmp("game_check_move", argv[1]) == 0){
    ok= test_game_check_move();
  }



  else{
    fprintf(stderr, "Error: test \"%s\" not found!\n", argv[1]);
    exit(EXIT_FAILURE);
  }


  // print test result
  if (ok){
    fprintf(stderr, "Test \"%s\" finished: SUCCESS\n", argv[1]);
    return EXIT_SUCCESS;
  }
  else{
    fprintf(stderr, "Test \"%s\" finished: FAILURE\n", argv[1]);
    return EXIT_FAILURE;
  }
}









