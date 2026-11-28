#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>


void manejador(int num){
	printf("Señal recibida %d\n", num);
	if ( signal(num, manejador)==SIG_ERR){
		fprintf(stderr, "ERROR al recibir la señal\n");
		exit(EXIT_FAILURE);
	}
}


int main ( int argc, char * argv[]){
	int n;
	if(argc!= 2 ){
		fprintf(stderr,"ERROR , USO: %s <numero>\n", argv[0]);
		exit(EXIT_SUCCESS);
	}
	if ( ( n = atoi(argv[1]))<=0){
		fprintf(stderr,"ERROR %d debe ser postivo\n", n);
		exit(EXIT_FAILURE);
	}
	if(signal(n, manejador)==SIG_ERR){
		fprintf(stderr,"ERROR al recibir la señal\n");
	}
	while(1){
		sleep(2);
	}
return EXIT_SUCCESS;
}
