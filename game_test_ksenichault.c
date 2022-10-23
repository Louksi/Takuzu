#define __USE_GNU
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "game_aux.h"

/* ********** ASSERT ********** */

#define ASSERT(expr)                                                                  \
  do                                                                                  \
  {                                                                                   \
    if ((expr) == 0)                                                                  \
    {                                                                                 \
      fprintf(stderr, "[%s:%d] Assertion '%s' failed!\n", __FILE__, __LINE__, #expr); \
      abort();                                                                        \
    }                                                                                 \
  } while (0)


bool test_dummy(){
    return true;
}


/* *********** DUMMY TEST *********** */

//game_play_move DONE
//game_is_over DONE
//game_restart DONE
//game_print DONE
//game_default DONE
//game_default_solution
bool test_game_play_move()
{
    game gtest=game_new_empty();
    game_play_move(gtest,0,0,S_ONE);
    ASSERT(gtest);
    if (game_get_square(gtest,0,0)==S_ONE){
        return true;
    }
    return false;
}


int test_game_is_over()
{
    game gsol=game_default_solution();
    ASSERT(gsol);
    if (game_is_over(gsol)){ //the default sol = game won normally
      return true;
    } 
    return false;
    //do i have to test on another game?
}



int test_game_print(){
  game gtest=game_new_empty();
  ASSERT(gtest);
  game_print(gtest);
  return true;
}


int test_game_restart()
{
  game gtest=game_new_empty();
  ASSERT(gtest);
    //test if all the squares (except immutable) are empty
    for (int i=0;i<DEFAULT_SIZE;i++){
        for (int j=0;j<DEFAULT_SIZE;j++){
            if (game_get_square(gtest,i,j)!=S_IMMUTABLE_ZERO ||game_get_square(gtest,i,j)!=S_IMMUTABLE_ONE){
                if (game_get_square(gtest,i,j)!=S_EMPTY){
                    return false;
                }
            }
        }
    }
    return true;
}

int test_game_default(){ //???
  game g=game_default();
  ASSERT(g);
    if (game_get_square(g,0,1)!=S_IMMUTABLE_ONE){
        return false;
    }
    if (game_get_square(g,0,2)!=S_IMMUTABLE_ZERO ){
        return false;
    }
    if (game_get_square(g,2,1)!=S_IMMUTABLE_ZERO ){
        return false;
    }
    if (game_get_square(g,2,4)!=S_IMMUTABLE_ZERO ){
        return false;
    }
    if (game_get_square(g,3,1)!=S_IMMUTABLE_ZERO ){
        return false;
    }
    if (game_get_square(g,3,2)!=S_IMMUTABLE_ONE){
        return false;
    }
    if (game_get_square(g,4,2)!=S_IMMUTABLE_ONE){
        return false;
    }
    if (game_get_square(g,4,5)!=S_IMMUTABLE_ZERO ){
        return false;
    }
    if (game_get_square(g,5,5)!=S_IMMUTABLE_ZERO) {
        return false;
    }
    return true;
}

int test_game_default_solution(){
  //game gtest=game_new_empty();
  //game gdefault=game_default_solution();
  //for (int i in moves.txt:
   // game_play_move(gtest,i[1],i[2],i[0]);
  /*echo "cat moves.txt" | ./game_text;
  if (game_equal(gtest, gdefault)){
    return true;
  }
  return false;*/
  return true;
}


/* ********** USAGE ********** */

void usage(int argc, char *argv[])
{
  fprintf(stderr, "Usage: %s <testname> [<...>]\n", argv[0]);
  exit(EXIT_FAILURE);
}

/* ********** MAIN ROUTINE ********** */

int main(int argc, char *argv[])
{
  if (argc == 1)
    usage(argc, argv);

  // start test
  fprintf(stderr, "=> Start test \"%s\"\n", argv[1]);
    bool ok = false;

  if (strcmp("dummy", argv[1]) == 0)
      ok = test_dummy();

  else if (strcmp("play_move", argv[1]) == 0)
      ok = test_game_play_move();
  
  else if (strcmp("is_over", argv[1]) == 0)
      ok = test_game_is_over();
  
  else if (strcmp("restart", argv[1]) == 0)
      ok = test_game_restart();
  
  else if (strcmp("print", argv[1]) == 0)
      ok = test_game_print();
  
  else if (strcmp("default", argv[1]) == 0)
      ok = test_game_default();
  
  else if (strcmp("default_solution", argv[1]) == 0)
      ok = test_game_default_solution();
  
  else
  {
    fprintf(stderr, "Error: test \"%s\" not found!\n", argv[1]);
    exit(EXIT_FAILURE);
  }

  // print test result
  if (ok)
  {
    fprintf(stderr, "Test \"%s\" finished: SUCCESS\n", argv[1]);
    return EXIT_SUCCESS;
  }
  else
  {
    fprintf(stderr, "Test \"%s\" finished: FAILURE\n", argv[1]);
    return EXIT_FAILURE;
  }
}
