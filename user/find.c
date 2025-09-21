#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fs.h"
#include "user/user.h"

char* get_filename(char *path){
    char *p;
    for(p = path + strlen(path);p >= path;p--){
        if(*p == '/') break;
    }
    return ++p;
}

int find(char *path,char *filename){
    int fd;
    struct stat st;
    struct dirent dire;
    char buf[512];
    char *p;
    if((fd = open(path,0)) < 0){
        fprintf(2,"fine:can not open %s\n",path);
        return 1;
    }
    if(fstat(fd,&st)){
        fprintf(2,"find:can not stat %s\n",path);
        close(fd);
        return 1;
    }
    switch (st.type)
    {
    case T_FILE: //path is a file
        //stcmp(char *p,char *q) to compare string a == string b ? 0 : length(a) - length(b))
        if(strcmp(get_filename(path),filename) == 0){
            //path as a file and name as same as target file
            printf("%s\n",path);
        }
        break;
    case T_DIR:
        if(strlen(path) + 1 + DIRSIZ + 1 > sizeof(buf)){
            printf("find:path too long\n");
            break;
        }
        strcpy(buf,path);//copy path to buf
        p = buf + strlen(buf);
        *p++ = '/';
        while(read(fd,&dire,sizeof(dire))){//fd offset will move with read
            if(dire.inum == 0) continue;
            if(!strcmp(dire.name,".") || !strcmp(dire.name,"..")) continue;
            memmove(p,dire.name,DIRSIZ);
            p[DIRSIZ] = 0;
            if(stat(buf,&st) < 0){
                printf("find: cannot stat %s\n",buf);
                continue;
            }
            find(buf,filename);
        }
        break;
    }
    close(fd);
    return 0;
}


int main(int argc,char *argv[]){
    if(argc != 3){
        fprintf(1,"err call\n");//find needs 3 arg,if argc != 3,error
        exit(1);
    }
    //use fun to find target file
    int status = find(argv[1],argv[2]);
    if(status) exit(1);
    exit(0);
}