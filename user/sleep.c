#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int t;

  if(argc != 2){
    exit(1);
  }
  else {
    printf("nothing happens for a little while\n");
    t = atoi(argv[argc-1]);
    sleep(t);
    exit(0);
  }
}
