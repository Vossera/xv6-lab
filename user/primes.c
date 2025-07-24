#include "kernel/types.h"
#include "user/user.h"

void dochildwork(int divider, int fdnum)
{
    printf("prime: %d\n", divider);
    int tempnum = 0;
    int flag = 0;
    int p[2];
    pipe(p);

    while(read(fdnum, &tempnum, sizeof(tempnum)) && tempnum <= 35)
    {
        if(tempnum % divider != 0)
        {
            if(flag == 0)
            {
                flag = 1;
                if(fork() == 0)
                {
                    close(p[1]);
                    dochildwork(tempnum, p[0]);
                    close(p[0]);
                }
            }
            write(p[1], &tempnum, sizeof(tempnum));
        }
    }
    close(p[1]);
    wait((int *) 0);
    exit(0);
}

int main(){
    int stop = 35;
    int p[2];
    pipe(p);
    if(fork() == 0)
    {
        close(p[1]);
        dochildwork(2, p[0]);
        close(p[0]);
        
    }else{
        close(p[0]);
        int i = 3;
        while(i <=stop){
            write(p[1], &i, sizeof(i));
            i ++;
        }
        close(p[1]);
    }
    wait((int *)0);
    exit(0);
}