#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
    int num [35], buf [35];
    int i, j;
    int pipefd [2];
    int prime, size;

    for(i = 0; i <34; i++) {
        num[i] = i + 2;
    }
    num[34] = 34;
    pipe(pipefd);
    write(pipefd[1], num, sizeof(num));

    while (fork()){   
        read(pipefd[0], buf, sizeof(buf));
        prime = buf [0];
        printf("prime %d\n", prime);
        j = 0;
        size = buf[34];
        for(i=0;i<size;i++){
            if(buf[i]%prime!=0){
                num[j] = buf[i];
                j++;
            }
        }
        if(j==0)
            break;
        num[34] = size - size/prime;
        write(pipefd[1], num, sizeof(num));
    }
    exit(0);
}

