#include "kernel/types.h"
#include "user/user.h"

int main(int argc, char *argv[]){
    printf("pingpong stressing\n");

    int p1[2];
    int p2[2];

    pipe(p1);
    pipe(p2);
    if(fork() == 0)
    {
        close(0); close(1);
        // child
        dup(p1[0]);
        dup(p2[1]);
        read(0, "1", 1);
        printf("%d: reveived ping\n", getpid());
        write(1, "1", 1);
        close(p1[1]);
        close(p1[0]);
        close(p2[0]);
        close(p2[1]);
    }else
    {
        close(0); close(1);
        dup(p2[0]);
        dup(p1[1]);
        printf("parent write\n");
        write(1, "1", 1);
        wait((int *) 0);
        read(0, "1", 1);
        printf("%d: reveived ping\n", getpid());
        close(p1[1]);
        close(p1[0]);
        close(p2[0]);
        close(p2[1]);
    }
    exit(0);
}
