#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"

char *curpath;


void findSpecificFileInDirectory(char *path, char* name)
{
    int fd;
    struct dirent de;
    char buf[512], *p;

    if((fd = open(path, 0)) < 0)
    {
        fprintf(2, "cannot open %s\n", path);
        return;
    }
    struct stat st;
    if(fstat(fd, &st) < 0){
        fprintf(2, "cannot stat %s\n", path);
        close(fd);
        return;
    }


    switch(st.type)
    {
        case T_FILE:
            fprintf(2, "This path is not a path of directory\n");
            break;

        case T_DIR:
            strcpy(buf, path);
            p = buf+strlen(buf);
            *p++ = '/';
            while(read(fd, &de, sizeof(de)) == sizeof(de))
            {
                if(de.inum == 0)
                    continue;
                memmove(p, de.name, DIRSIZ);
                p[DIRSIZ] = 0;
                if(stat(buf, &st) < 0){
                    printf("ls: cannot stat %s\n", buf);
                    continue;
                }
                if(st.type == 2){
                    if(strcmp(name, de.name) == 0)
                    {
                        fprintf(1, "%s\n", buf);
                    }
                }else if(st.type == 1)
                {
                    // . and ..
                    if(strcmp(".", de.name) == 0 || strcmp("..", de.name) == 0)
                    {
                        continue;
                    }
                    // others
                    findSpecificFileInDirectory(buf, name);
                }
            }
            
            break;
        break;
    }
    close(fd);
    return;
}

int main(int argc, char *argv[])
{
    curpath = argv[1];
    findSpecificFileInDirectory(argv[1], argv[2]);
    exit(0);
}