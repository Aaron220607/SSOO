#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>
#include <signal.h>
#include <fcntl.h>

int count = 0;
int n;
void manejador(int num){
	++count;
	printf("Recibido señal %d  con numero %d\n",count,num);
	if(count ==n){
		printf("Terminando el proceso padre\n");
		exit(EXIT_SUCCESS);
	}else{
		if(signal(SIGINT,manejador)==SIG_ERR){
			fprintf(stderr,"ERROR al cargar el manejador\n");
			exit( EXIT_FAILURE);
		}
	}
}
int main(int argc, char * argv[]){
	int i;
	if(argc!=2){
		fprintf(stderr,"ERROR en el numero de argumentos\n");
		return EXIT_FAILURE;
	}
	if(signal(SIGINT, manejador)==SIG_ERR){
		fprintf(stderr,"ERROR al cargar la señal\n");
		return EXIT_FAILURE;
	}
	if((n=atoi(argv[1]))<=0){
		fprintf(stderr,"ERROR %s debe de ser un numero positivo\n",argv[1]);
		return EXIT_FAILURE;
	}
	for(i = 0;i<n;i++){
		switch(fork()){
			case -1:
				fprintf(stderr,"ERROR al crear los procesos\n");
				return EXIT_FAILURE;
			case 0:
				execl("hijo1","hijo1",NULL);
				fprintf(stderr,"ERROR al ejecutar hijo1\n");
				return EXIT_FAILURE;
			default:
				break;
		}
	}
	while(1);
	return EXIT_SUCCESS;
}
