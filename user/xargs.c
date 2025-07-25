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
    while (read(0, &tmp, sizeof(char)))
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

            
            //exec command
            if(fork() == 0)
            {
                exec(argv[1], parameters);
                exit(0);
            }else{
                wait((int *) 0);
            }

            // resetup
            free(parameters);
            char **parameters = (char**)malloc(MAXARG * sizeof(char*));
            int parai = 0;
            for (int i = 0; i < argc-1; i++)
            {
                parameters[parai++] = argv[i+1];
            }
        }else {
            buf[bufi] = tmp;
            bufi++;
        }
    }

    // 还有最后一个参数呢
    exit(0);
    
}