#include "kernel/types.h"//important
#include "user/user.h"//basic sys_call


void prime(int p[2]){
    int x,y;
    int child_p[2];
    close(p[1]);//ready to read from pipe

    if(read(p[0],&x,sizeof(int))){
    //if pipe empty && write close ,read == 0;
        fprintf(1,"prime %d\n",x);
        pipe(child_p);//creat a new pipe for child
        int pid =  fork();
        if(pid > 0){
            close(child_p[0]);
            while(read(p[0],&y,sizeof(int))){
                if(y % x != 0){
                    write(child_p[1],&y,sizeof(int));
                }
            }
            close(p[0]);
            close(child_p[1]);
            int status;
            wait(&status);
        }
        else if(pid == 0){
            prime(child_p);
        }
    }
    exit(0);
}



int main(void){
    int p[2];
    pipe(p);//creat origin pipe for parent

    int pid = fork();//creat first child process
    if(pid == 0){
        //child process
        prime(p);
    }
    else if(pid > 0){
        close(p[0]);
        for(int i = 2;i <= 35;i++){
            write(p[1],&i,sizeof(int));//write num 2-35 to child to choose
        }
        close(p[1]);//write over,close write entry
        int status;//a ptr from parent
        wait(&status);//check child end or not
    }
    else{
        fprintf(2,"fork error\n");
        exit(1);
    }
    exit(0);
}