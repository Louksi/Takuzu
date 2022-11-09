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
  game gtest= game_default();
  ASSERT(gtest);

  square play= S_ZERO;
  uint x= 0, y= 0;
  game_play_move(gtest, y, x, play);

  int answr= game_get_number(gtest, y, x);

  game_delete(gtest);

  if (answr!= 0){
    return false;
  }
  return true;
}


//********** TEST GET NEXT SQUARE **********
// out - zero - one - empty
bool test_game_get_next_square(){
  game gtest= game_default();
  ASSERT(gtest);

  uint x= 0, y= 0;
  direction dir= DOWN;
  square play= S_ZERO;
  int dist= 0;
  game_set_square(gtest, y+dist, x, play);

  if (game_get_next_square(gtest, y, x, dir, dist)!= game_get_square(gtest, y+dist, x)){
    game_delete(gtest);
    return EXIT_FAILURE;
  }


  play= S_ONE;
  game_set_square(gtest, y+dist, x, play);

  if (game_get_next_square(gtest, y, x, dir, dist)!= game_get_square(gtest, y+dist, x)){
    game_delete(gtest);
    return EXIT_FAILURE;
  }


  play= S_EMPTY;
  game_set_square(gtest, y+dist, y, play);

  if (game_get_next_square(gtest, y, x, dir, dist)!= game_get_square(gtest, y+dist, x)){
    game_delete(gtest);
    return EXIT_FAILURE;
  }


  dir= UP;
  dist= 1;

  if (game_get_next_square(gtest, y, x, dir, dist)!= -1){
    game_delete(gtest);
    return EXIT_FAILURE;
  }

  dir= DOWN;
  uint yout= DEFAULT_SIZE-1;

  if (game_get_next_square(gtest, yout, x, dir, dist)!= -1){
    game_delete(gtest);
    return EXIT_FAILURE;
  }

  game_delete(gtest);
  return EXIT_SUCCESS;
}


//********** TEST GET NEXT NUMBER **********
bool test_game_get_next_number(){
  game gtest= game_default();
  ASSERT(gtest);

  uint x= 0, y= 0;
  direction dir= DOWN;
  square play= S_ZERO;
  int dist= 0;
  game_play_move(gtest, y+dist, x, play);

  if (game_get_next_number(gtest, y, x, dir, dist)!= game_get_number(gtest, y+dist, x)){
    game_delete(gtest);
    return EXIT_FAILURE;
  }


  play= S_ONE;
  game_play_move(gtest, y+dist, x, play);

  if (game_get_next_number(gtest, y, x, dir, dist)!= game_get_number(gtest, y+dist, x)){
    game_delete(gtest);
    return EXIT_FAILURE;
  }


  play= S_EMPTY;
  game_play_move(gtest, y+dist, x, play);

  if (game_get_next_number(gtest, y, x, dir, dist)!= -1){
    game_delete(gtest);
    return EXIT_FAILURE;
  }


  dir= UP;
  dist= 1;

  if (game_get_next_number(gtest, y, x, dir, dist)!= -1){
    game_delete(gtest);
    return EXIT_FAILURE;
  }

  dir= DOWN;
  uint yout= DEFAULT_SIZE-1;

  if (game_get_next_number(gtest, yout, x, dir, dist)!= -1){
    game_delete(gtest);
    return EXIT_FAILURE;
  }


  game_delete(gtest);
  return EXIT_SUCCESS;
}


//********** TEST IS EMPTY **********
bool test_game_is_empty(){
  game gtest= game_default();
  ASSERT(gtest);

  uint x=0, y=0;
  square play= S_EMPTY;
  game_set_square(gtest, y, x, play);

  bool answr= game_is_empty(gtest, y, x);

  if (answr!= true){
    game_delete(gtest);
    return EXIT_FAILURE;
  }

  play= S_ONE;
  game_set_square(gtest, y, x, play);

  bool answr2= game_is_empty(gtest, y, x);

  game_delete(gtest);

  game_delete(gtest);

  if (answr2!= false){
    game_delete(gtest);
    return EXIT_FAILURE;
  }


  return true;
}


//********** TEST IS IMMUTABLE **********
bool test_game_is_immutable(){
  game gtest= game_default();
  ASSERT(gtest);

  uint x=0, y=2;

  bool answr= game_is_immutable(gtest, y, x);
  if (answr== false){
    game_delete(gtest);
    return EXIT_FAILURE;
  }

  y=0;
  bool answr2= game_is_immutable(gtest, y, x);

  game_delete(gtest);

  if (answr2== true){
    game_delete(gtest);
    return EXIT_FAILURE;
  }


  return true;

}


//********** TEST HAS ERROR **********
bool test_game_has_error(){
  game gtest= game_default();
  ASSERT(gtest);

  uint x=1, y=1;
  square play= S_ZERO;
  game_play_move(gtest, y, x, play);


  int answr= game_has_error(gtest, y, x);

  game_delete(gtest);


  if (answr!= 0){
    return true;
  }
  return false;

}


//********** TEST CHECK MOVE **********
bool test_game_check_move(){
  game gtest= game_default();
  ASSERT(gtest);

  uint x=4, y=1;
  square play= S_ZERO;
  game_play_move(gtest, y, x, play);

  bool answr= game_check_move(gtest, y, x, play);

  if (answr!= true){
    return false;
  }


  x= 5, y= 5;                                       //check immutable
  bool answr2= game_check_move(gtest, y, x, play);

  game_delete(gtest);

  if (answr2!= false){
    return false;
  }


  return true;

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









