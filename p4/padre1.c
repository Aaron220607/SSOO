#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <sys/types.h>
#include <fcntl.h>

int count = 0;
int n;

void Manejador(int num){
	++count;
	printf("Se ha recibido la señal %d, total: %d\n",num, count);
	if(count==n){
		printf("Fin del proceso padre\n");
		exit(EXIT_SUCCESS);
	}
	if(signal(SIGINT,Manejador)==SIG_ERR){
		fprintf(stderr,"ERROR al manipula la señal\n");
		exit(EXIT_FAILURE);
	}
}


int main( int argc, char * argv[]){
	int i;
	if(argc != 2){
		fprintf(stderr,"ERROR en el nuemro de argumentos\n");
		return EXIT_FAILURE;
	}
	if(signal(SIGINT, Manejador)==SIG_ERR){
		fprintf(stderr,"ERROR al manipular la señal\n");
		return EXIT_FAILURE;
	}
	if((n = atoi(argv[1]))<=0){
		fprintf(stderr,"ERROR debe ser positivo %s\n",argv[1]);
		return EXIT_FAILURE;
	}
	for( i = 0;i<n;i++){
		switch(fork()){
			case -1:
				fprintf(stderr,"ERROR en la creacion de procesos hijos\n");
				return EXIT_FAILURE;
				break;
			case 0 :
				execl("hijo1","hijo1",NULL);
				fprintf(stderr,"ERROR ala ejecutar los hijos\n");
				return EXIT_FAILURE;
				break;
			default:
				break;
		}
	}
	while(1);
	return EXIT_SUCCESS;
}
