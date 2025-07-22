#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"

void 
find(char *path, char *object)
{
    char buf[512], *p;
    int fd;
    struct dirent de;
    struct stat st;

    if((fd = open(path, 0)) < 0){
        fprintf(2, "find: cannot open %s\n", path);
        return;
    }

    if(fstat(fd, &st) < 0){
        fprintf(2, "find: cannot open %s\n", path);
        close(fd);
        return;
    }

    if(st.type != T_DIR){
        return;
    }
    
    strcpy(buf, path);
    p = buf+strlen(buf);
    *p++ = '/';
    while(read(fd, &de, sizeof(de)) == sizeof(de)){
        if(de.inum == 0)
            continue;
        memmove(p, de.name, sizeof(de.name));
        p[sizeof(de.name)] = 0;
        if(stat(buf, &st) < 0){
            printf("find: cannot stat %s\n", buf);
            continue;
        }
        if(st.type == T_FILE){
            if(strcmp(object, p)==0){
                 printf("%s\n", buf);
            }
            continue;
        }
        if(st.type==T_DIR){
            if(p[0]!='.'){
                find(buf, object);
            }
        }
    }
    close(fd);
}

int
main(int argc, char *argv[])
{
    if(argc!=3){
        exit(1);
    }
    find(argv[1], argv[2]);
    exit(0);
}