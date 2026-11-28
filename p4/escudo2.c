#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

void manejador( int num){
printf("Señal recivida %d\n",num);
_exit(EXIT_SUCCESS);
}


int main ( int argc, char * argv[]){
	int num;
	if(argc !=2 ){
		fprintf(stderr,"ERROR uso %s <num>\n",argv[0]);
		exit(EXIT_FAILURE);
	}
	if ((num = atoi(argv[1]))<=0){
		fprintf(stderr,"ERROR debe ser positivo %d\n",num);
		exit(EXIT_FAILURE);
	}
	if(signal(num,manejador)==SIG_ERR){
		fprintf(stderr,"ERROR en la señal\n");
		exit(EXIT_FAILURE);
	}
	while(1);
}


