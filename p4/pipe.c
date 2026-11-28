#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

int main ( int argc, char * argv[]){
	int fd[2];
	int pid;
	int status;
	int i;
	if ( argc !=3){
		fprintf(stderr,"ERROR en el numero de argumentos\n");
		return EXIT_FAILURE;
	}
	if(pipe(fd)!=0){
		fprintf(stderr,"ERROR al crear la tuberia\n");
		return EXIT_FAILURE;
	}
	switch(fork()){
		case -1:
			fprintf(stderr,"ERROR al crear el proceso\n");
			return EXIT_FAILURE;
		case 0:
			close(1);
			if(dup(fd[1])!=1){
				fprintf(stderr,"ERROR al duplicar \n");
				return EXIT_FAILURE;
			}
			close(fd[0]); close(fd[1]);
			execlp(argv[1],argv[1],NULL);
			fprintf(stderr,"ERROR al ejecutar %s\n", argv[1]);
			return EXIT_FAILURE;
		default:
			close(fd[1]);
			break;
	}
	switch(fork()){
		case -1:
			fprintf(stderr,"ERROR al crear el proceso\n");
			return EXIT_FAILURE;
		case 0:
			close(0);
			if(dup(fd[0])!=0){
				fprintf(stderr,"ERROR al duplicar \n");
				return EXIT_FAILURE;
			}
			close(fd[0]); close(fd[1]);
			execlp(argv[2],argv[2],NULL);
			fprintf(stderr,"ERROR al ejecutar %s\n", argv[2]);
			return EXIT_FAILURE;
		default:
			close(fd[0]);
			break;
	}
	for( i = 0; i<2;i++){
		if((pid=wait(&status))==-1){
			fprintf(stderr,"ERROR al esperar los procesos\n");
			continue;
		}
		if(WIFEXITED(status)){
			printf("fin del proces %d %d\n",pid,WEXITSTATUS(status));
		}else{
			printf("fin del proceso %d %d\n",pid,WTERMSIG(status));
		}
	}

	return EXIT_SUCCESS;
}
