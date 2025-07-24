#include "kernel/types.h"
#include "user/user.h"

int main(int argc, char *argv[]){

    int p1[2];
    int p2[2];

    if (pipe(p1) == -1 || pipe(p2) == -1) {
        fprintf(2, "Error: pipe creation failed.\n");
        exit(1);
    }
    if(fork() == 0)
    {
        char buf[1];
        
        close(p1[1]);
        close(p2[0]);
        if (read(p1[0], buf, 1) != 1) {
            fprintf(2, "child read failed\n");
            exit(1);
        }
        // read(p1[0], buf, 1); 
        close(p1[0]);
        printf("%d: received ping\n", getpid());
        write(p2[1], "1", 1);
        close(p2[1]);

    }else
    {
        close(p1[0]);
        close(p2[1]);
        char buf[1];
        buf[0] = '1';
        write(p1[1], buf, 1);
        close(p1[1]);
        if (read(p2[0], buf, 1) != 1) {
            fprintf(2, "parent read failed\n");
            exit(1);
        }
        close(p2[0]); 
        printf("%d: received pong\n", getpid());

    }
    exit(0);
}
