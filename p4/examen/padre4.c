#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <wait.h>

int main(int argc, char *argv[]){
	int i ;
	int pid;
	int status;
	if(argc<2){
		fprintf(stderr,"ERROE en el numero de argumentos\n");
		return EXIT_FAILURE;
	}
	for( i=0;i<argc-1;i++){
		switch(fork()){
			case -1 :
				fprintf(stderr,"ERROR al crear los procesos\n");
				return EXIT_FAILURE;
			case 0:
				printf("proceso %d\n",getpid());
				execlp("wc","wc","-l", argv[i+1],NULL);
				fprintf(stderr,"ERRROR al ejecutar wc \n");
				continue;
				break;
			default:
				sleep(1);
				break;
		}
	}
	for(i=0;i<argc-1;i++){
		if((pid=wait(&status))==-1){
			fprintf(stderr,"ERROR al espera del hijo\n");
			continue;
		}
		printf("Fin proceso %d\n",pid);
	}
	return  EXIT_SUCCESS;
}

