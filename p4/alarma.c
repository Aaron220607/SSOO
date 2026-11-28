#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

void manejador(int num){
	static int total = 0;
	printf("Alarma %d\n",++total);
	if(signal(num,manejador)==SIG_ERR){
		fprintf(stderr,"ERROR al recibir la seña\n");
		exit(EXIT_FAILURE);
	}
}


int main( int argc, char * argv[]){
	int seg;
	if(argc != 2){
		fprintf(stderr,"ERROR. USO %s <numero>\n", argv[0]);
		exit(EXIT_FAILURE);
	}
	if ( (seg = atoi(argv[1]))<=0){
			fprintf(stderr,"ERROR: %d deben ser enteros positivos\n",seg);
			exit(EXIT_FAILURE);
	}
	if (signal(SIGALRM, manejador)==SIG_ERR){
		fprintf(stderr,"ERROR al recibir la alarma\n");
		exit(EXIT_FAILURE);
	}
	while(1){
		alarm(seg);
		pause();
	}
}
