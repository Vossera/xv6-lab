#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/param.h"
#include "user/user.h"


int main(int argc, char *argv[])
{
    // read from standard input?
    char buf[512]; // for par str
    char **parameters = (char**)malloc(MAXARG * sizeof(char*));
    int parai = 0;
    int bufi = 0;
    for (int i = 0; i < argc-1; i++)
    {
        parameters[parai++] = argv[i+1];
    }
    char tmp;
    //char *command = argv[1];
    while (read(0, &tmp, sizeof(char)) > 0)
    {
        if(tmp == ' ')
        {
            // read buf str to parameters
            char *tmpstring = (char *)malloc(sizeof(char) * (strlen(buf) + 1));
            memcpy(tmpstring, buf, strlen(buf) + 1);
            bufi = 0;
            while (buf[bufi] != '\0')
            {
                buf[bufi++] = '\0';
            }
            bufi = 0;
            parameters[parai] = tmpstring;
            parai++;
        }else if(tmp == '\n'){
            // read buf str to parameters
            char *tmpstring = (char *)malloc(sizeof(char) * (strlen(buf) + 1));
            memcpy(tmpstring, buf, strlen(buf) + 1);
            bufi = 0;
            while (buf[bufi] != '\0')
            {
                buf[bufi++] = '\0';
            }
            bufi = 0;
            parameters[parai] = tmpstring;
            parai++;

            parameters[parai] = 0; // 确保参数数组以 NULL 结尾
            //exec command
            if(fork() == 0)
            {
                exec(argv[1], parameters);
                exit(0);
            }else{
                wait((int *) 0);
            }

            // resetup
            // 释放动态分配的参数（从 argc - 1 开始）
                for (int i = argc - 1; i < parai; i++) {
                    free(parameters[i]);
                    parameters[i] = 0;
                }
                parai = argc - 1; // 恢复初始参数计数
        }else {
    
            buf[bufi] = tmp;
            bufi++;
        }
    }
    if (bufi > 0) {
        buf[bufi] = '\0';
        char *tmpstring = (char *)malloc(sizeof(char) * (bufi + 1));
        if (!tmpstring) {
            fprintf(2, "malloc failed\n");
            exit(1);
        }
        memcpy(tmpstring, buf, bufi + 1);
        parameters[parai++] = tmpstring;
        parameters[parai] = 0;

        if (fork() == 0) {
            exec(argv[1], parameters);
            fprintf(2, "exec %s failed\n", argv[1]);
            exit(1);
        } else {
            wait((int *)0);
        }
    }


    exit(0);
    
}