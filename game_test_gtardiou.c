# include <stdlib.h>
# include <stdio.h>
# include <stdbool.h>


int test_dummy(){
    return EXIT_SUCCESS;
}

/*int main(int argc, char* argv[]){
    if (argc !=2){
        return EXIT_FAILURE;
    }

    bool test;
    if (argv[1]=="dummy"){
        printf("test exit success\n");
        test=test_dummy();
    }
    else{
        printf("test exit failure\n");
        test=false;
        return EXIT_FAILURE;
    }
    
    return EXIT_SUCCESS;
}*/



/* ********** USAGE ********** */

void usage(int argc, char *argv[])
{
  fprintf(stderr, "Usage: %s <testname> [<...>]\n", argv[0]);
  exit(EXIT_FAILURE);
}

/* ********** MAIN ROUTINE ********** */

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
  else{
    fprintf(stderr, "Error: test \"%s\" not found!\n", argv[1]);
    exit(EXIT_FAILURE);
  }

  // print test result
  if (ok==0){
    fprintf(stderr, "Test \"%s\" finished: SUCCESS\n", argv[1]);
    return EXIT_SUCCESS;
  }
  else{
    fprintf(stderr, "Test \"%s\" finished: FAILURE\n", argv[1]);
    return EXIT_FAILURE;
  }
}
