#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
	if(argc != 1){
		fprintf(2,"Error\n");
		exit(1);
	}
	int p1[2];//pipe ptr
	int p2[2];
	//initialize pipe
	pipe(p1);//parent->child
	pipe(p2);//child->parent
	//int pipe(int *pipefd[2])
	//fd:file descriptor
	//pipefd[0] fd want read
	//pipefd[1] fd want write
	int pid = fork();
	int size = 0;
	char buf[5];//save less than 4 byte,last one is "\n"
	if(pid == 0){
		//child process,child is reading
		//read byte from parent
		//ssize_t read(int fd, void *buf, size_t count)
		//*fd*:stdin:0;stdout:1;stderr:2;for_file:open()return;for_pipe:pipe()return;
		//reading:
		close(p1[1]);//close write before read
		if((size = read(p1[0],buf,sizeof(buf))) > 0){//read byte.size > 0,effective
			printf("%d: received ",getpid());
			//ssize_t write(int fd, const void *buf, size_t count);
			write(1,buf,sizeof(buf));
		}
		else printf("%d: reveived failed",getpid());
		//writing:
		close(p2[0]);
		write(p2[1],"pong\n",5);
		exit(0);
	}
	else if(pid > 0){
		//first first
		//parent process,write to child
		//writing:
		close(p1[0]);//remember:close read before write
		write(p1[1],"ping\n",5);
		wait(0);
		//reading:
		close(p2[1]);//close child write
		//parent ready to read
		if((size = read(p2[0],buf,sizeof(buf))) > 0){
			printf("%d: received ",getpid());
			write(1,buf,sizeof(buf));
		}
		else printf("%d: received failed\n",getpid());
	}
	else printf("fork error\n");
	exit(0);
}