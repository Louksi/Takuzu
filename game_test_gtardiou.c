# include <stdlib.h>
# include <stdio.h>
# include <stdbool.h>
# include <string.h>

# include "game.h"




/* ********** ASSERT ********** 


#define ASSERT(expr)                                                                  \
  do                                                                                  \
  {                                                                                   \
    if ((expr) == 0)                                                                  \
    {                                                                                 \
      fprintf(stderr, "[%s:%d] Assertion '%s' failed!\n", __FILE__, __LINE__, #expr); \
      abort();                                                                        \
    }                                                                                 \
  } while (0)

*/

/* ********** TEST DUMMY ********** */

bool test_dummy(){
    return 1;
}

/*
game_get_number *DONE

game_get_next_square *DONE

game_get_next_number *DONE

game_is_empty *DONE

game_is_immutable *DONE

game_has_error *DONE

game_check_move *DONE
*/

/* ********** TEST GET NUMBER ********** 
bool test_get_number(uint coord){
  game gtest= game_default();
  ASSERT(gtest);

  int answr= game_get_number(gtest, coord, coord);
  if (answr!= -1 || answr!= 0 || answr!= 1){
    return false;
  }
  else{
    return true;
  }
}
*/

/* ********** TEST GET NEXT SQUARE ********** 
bool test_get_next_square(uint coord, direction dir){
  game gtest= game_default();
  ASSERT(gtest);

  int answr= game_get_next_square(gtest, coord, coord, dir, coord+1);
  if (answr!= S_EMPTY || answr!= S_ONE || answr!= S_ZERO){
    return false;
//  }
//  else{
//    return true;
//  }
//}
//*/

/* ********** TEST GET NEXT NUMBER ********** 
bool test_get_next_number(uint coord, direction dir){
  game gtest= game_default();
  ASSERT(gtest);

  int answr= game_get_next_number(gtest, coord, coord, dir, coord+1);
  if (answr!= -1 || answr!= 0 || answr!= 1){
    return false;
  }
  else{
    return true;
  }
}
*/

/* ********** TEST IS EMPTY ********** 
bool test_is_empty(uint coord){
  game gtest= game_default();
  ASSERT(gtest);

  bool answr= game_is_empty(gtest, coord, coord);
  if (answr!= false || answr!= true){
    return false;
  }
  else{
    return true;
  }
}
*/

/* ********** TEST IS IMMUTABLE ********** 
bool test_is_immutable(uint coord){
  game gtest= game_default();
  ASSERT(gtest);

  bool answr= game_is_immutable(gtest, coord, coord);
  if (answr!= false || answr!= true){
    return false;
  }
  else{
    return true;
  }
}
*/

/* ********** TEST HAS ERROR ********** 
bool test_has_error(uint coord){
  game gtest= game_default();
  ASSERT(gtest);
  
  int answr= game_has_error(gtest, coord, coord);
  if (answr!= 0 // || answr== error code //){
    return false;
  }
  else{
    return true;
  }
}
*/

/* ********** TEST CHECK MOVE ********** 
bool test_check_move(uint coord, square svalue){
  game gtest= game_default();
  ASSERT(gtest);
  
  bool answr= game_check_move(gtest, coord, coord, svalue);
  if (answr!= true || answr!= false){
    return false;
  }
  else{
    return true;
  }
}
*/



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
/*
  uint test0= 0;
  uint test3= 3;
  uint test99= DEFAULT_SIZE+1;
  enum UP;
  square S_ONE;
*/


  if (strcmp("dummy", argv[1]) == 0){
    ok= test_dummy();
  }

/*
  else if (test_get_number(test0)== true){
    ok= test_get_number(test0);
  }
  else if (test_get_number(test99)== true){
    ok= test_get_number(test99);
  }


  else if (test_get_next_square(test0, UP)== true){
    ok= test_get_next_square(test0, UP);
  }
  else if (test_get_next_square(test99, UP)== true){
    ok= test_get_next_square(test99, UP);
  }
  else if (test_get_next_square(test3, UP)== true){
    ok= test_get_next_square(test3, UP);
  }


  else if (test_get_next_number(test99, UP)== true){
    ok= test_get_next_number(test99, UP);
  }
  else if (test_get_next_number(test0, UP)== true){
    ok= test_get_next_number(test0, UP);
  }
  else if (test_get_next_number(test3, UP)== true){
    ok= test_get_next_number(test3, UP);
  }


  else if (test_is_empty(test0)== true){
    ok= test_is_empty(test0);
  }
  else if (test_is_empty(test99)== true){
    ok= test_is_empty(test99);
  }
  else if (test_is_empty(test3)== true){
    ok= test_is_empty(test3);
  }


  else if (test_is_immutable(test0)== true){
    ok= test_is_immutable(test0);
  }
  else if (test_is_immutable(test99)== true){
    ok= test_is_immutable(test99);
  }
  else if (test_is_immutable(test3)== true){
    ok= test_is_immutable(test3);
  }


  else if (test_has_error(test0)== true){
    ok= test_has_error(test0);
  }
  else if (test_has_error(test99)== true){
    ok= test_has_error(test99);
  }
  else if (test_has_error(test3)== true){
    ok= test_has_error(test3);
  }

  else if (test_check_move(test0, S_ONE)== true){
    ok= test_check_move(test0, S_ONE);
  }
  else if (test_check_move(test99, S_ONE)== true){
    ok= test_check_move(test99, S_ONE);
  }
  else if (test_check_move(test3, S_ONE)== true){
    ok= test_check_move(test3, S_ONE);
  }

*/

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
