#define _POSIX_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>
#include <fcntl.h>

#define HIJO "hijo5"
int main(int argc, char * argv[]){
	int numhijos;
	int i;
	int pid;
	if( argc !=2){
		fprintf(stderr,"Error en el numero de argumentos\n");
		return EXIT_FAILURE;
	}
	if((numhijos = atoi(argv[1]))<=0){
		fprintf(stderr,"El numero debe de ser positivo\n");
		return EXIT_FAILURE;
	}
	pid_t pids[numhijos];
	for(i=0;i<numhijos;i++){
		switch(pids[i]=fork()){
			case -1 :
				fprintf(stderr,"Error al crear el hijo\n");
				return EXIT_FAILURE;
			case 0:
				execl(HIJO,HIJO,NULL);
				fprintf(stderr,"Error el ejecutar %s\n",HIJO);
				return EXIT_FAILURE;
			default:
				sleep(1);
				break;
		}
	}
	for(i=0;i<numhijos;i++){
		sleep(1);
		if(kill(pids[i],SIGINT)==-1){
				fprintf(stderr,"Error al enviar la señal\n");
		}
	}
	sleep(1);
	for(i=0;i<numhijos;i++){
		if((pid=wait(NULL))==-1){
			fprintf(stderr,"Error en la espera\n");
			continue;
		}
		printf("fin del hijo %d\n",pid);
	}
	return EXIT_SUCCESS;
}
