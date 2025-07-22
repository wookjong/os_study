#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
    if(argc != 1) 
        exit(1);
    else {
        int pipefd[2];
        pipe(pipefd);
        
        char* c1 = "a";
        char* buf [strlen(c1)];
        write(pipefd[1], c1, sizeof(c1));
        int rc = fork();
        if (rc == 0) {
            read(pipefd[0], buf, sizeof(buf));
            write(pipefd[1], buf, sizeof(buf));
            printf("%d: received ping\n", (int)getpid());
        }
        else{
            wait(0);
            read(pipefd[0], buf, sizeof(buf));
            printf("%d: received pong\n", (int)getpid());
        }
    }
    exit(0);
}