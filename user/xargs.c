#include "kernel/types.h"
#include "kernel/param.h"
#include "user/user.h"

int main(int argc,char *argv[]){
    int buf_p,readlen;
    char* new_argv[MAXARG];
    char buf[512];

    for(int i = i;i < argc;i++){
        new_argv[i - 1] = argv[i];//copy command and args without the first command
    }
    while(1){
        buf_p = -1;
        do{
            buf_p++;
            readlen = read(0,&buf[buf_p],sizeof(char));
        }while(readlen > 0 && buf[buf_p] != '\n');
        if(readlen == 0 && buf_p == 0) break;
        buf[buf_p] = '\0';
        new_argv[argc - 1] = buf;
        new_argv[argc] = 0;
        if(fork() == 0){
            exec(new_argv[0],new_argv);
            exit(0);
        }
        else wait(0);
    }
    exit(0);
}