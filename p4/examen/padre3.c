#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <ctype.h>
#include <sys/wait.h>

#define HIJO "hijo3"


int main(int argc, char * argv[]){
	int fd[2];
	int i;
	int pid;
	char letra;
	if(argc < 2 ){
		fprintf(stderr,"ERROR en el numero de argumentoes\n");
		return EXIT_FAILURE;
	}
	if(pipe(fd)==-1){
		fprintf(stderr,"ERROR al crear la tuberia\n");
		return EXIT_FAILURE;
	}
	for(i=0;i<argc-1;i++){
		switch(fork()){
			case -1 :
				fprintf(stderr,"ERROR al crear el proceso\n");
				return EXIT_FAILURE;
			case 0:
				close(1);
				if(dup(fd[1])==-1){
					fprintf(stderr,"ERROR al duplicar \n");
					return EXIT_FAILURE;
				}
				execl(HIJO,HIJO,argv[i+1],NULL);
				fprintf(stderr,"ERROR al ejecutar %s\n",HIJO);
				return EXIT_FAILURE;
			default:
				break;
		}
	}
	close(fd[1]);
	for (i=0;i<argc-1;i++){
		if((pid = wait(NULL))==-1){
			fprintf(stderr,"ERROR al esperar\n");
			continue;
		}
		if(read(fd[0],&letra,1)==1){
		printf("Hijo %d letra %c\n",pid,letra);
		}
	}
	close(fd[0]);
	return EXIT_SUCCESS;
}

