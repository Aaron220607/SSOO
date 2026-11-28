#define _POSIX_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>

int main ( int argc, char * argv[]){
	int num;
	int pid;

	if ( argc != 3 ) {
		fprintf(stderr, "ERROR USO %s <num> <pid>\n",argv[0]);
	       exit(EXIT_FAILURE);
	}
	if ( (num = atoi(argv[1]))<=0){
	fprintf(stderr,"ERROR %d debe ser positivo \n",num);
	exit(EXIT_FAILURE);
	}
	if((pid = atoi(argv[2]))<=0){
		fprintf(stderr,"ERROR %d debe ser positivo\n",pid);
		exit(EXIT_FAILURE);
	}
	if(kill(pid, num)!=0){
		fprintf(stderr,"ERROR al terminiar el proceso %d\n",pid);
		exit(EXIT_FAILURE);
	}
	return EXIT_SUCCESS;
}	
