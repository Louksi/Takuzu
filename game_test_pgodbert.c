#define __USE_GNU
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"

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

/* *********** DUMMY TEST *********** */

bool test_dummy()
{
    return true;
}

/* ************ ToDo List *********** */ 
/*
game_new *TODO

game_new_empty *DONE

game_copy *TODO

game_equal *TODO

game_delete *TODO

game_set_square *TODO

game_get_square *TODO
*/

/* ************ game_new *********** */
/*
bool test_game_new()
{
    //TODO : init the array, pass it as an argument of the function and check if the ame has been created
    return true;
}
*/

/* ******** game_new_empty ********* */
/*
bool test_game_new_empty()
{
    game gtest = game_new_empty();
    ASSERT(gtest);

    for(int i=0; i<DEFAULT_SIZE; i++)
    {
        for(int j=0; j<DEFAULT_SIZE; j++)
        {
            if(!game_is_empty(gtest, i,j))
                return false;
        }   
    }

    return true;
}
*/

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
/*
  else if (strcmp("game_new", argv[1]) == 0)
    ok = test_game_new();

  else if (strcmp("game_new_empty", argv[1]) == 0)
    ok = test_game_new_empty();
*/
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
