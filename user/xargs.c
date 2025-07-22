#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/param.h"


int
main(int argc, char *argv[])
{
  char buf[512];
  char *arg[MAXARG];
  int pid;
  int base;
  int start=1;
  int narg = 1;

  if(argc < 2){
    exit(1);
  }

  if(!strcmp(argv[1], "-n")){
    narg = atoi(argv[2]);
    start = 3;
  }

  for(int i =start; i<argc ; i++){
    arg[i-start] = argv[i];
  }
  base = argc-start;

  while(1){
    int pipe_fd[2]; //pp[0]: read, pp[1]: write
    pipe(pipe_fd);
    pid = fork();
    if(pid < 0){
      exit(-1);
    }
    else if(pid == 0){//parent
      printf("parent\n");
      close(pipe_fd[1]); //only read, not write
      wait(0);
      char* command[MAXARG];
      read(pipe_fd[0], command, sizeof(command));
      for(int i = 0; i < argc;i++){
        printf("%s ", command[i]);
      }
      exec(arg[0], arg);
      break;
    }
    else{//child
      printf("child\n");
      close(pipe_fd[0]); //only write, not read
      for(int j = 0; j <narg ;j++){
        gets(buf, sizeof(buf));
        if(!strcmp(buf,"\n")&&(j<(narg-1))){
          exit(0);
        }
        arg[base+j] = buf;
      }
      write(pipe_fd[1], arg, sizeof(arg)+sizeof(buf));
      break;
    }
  }
  return 0;
}

