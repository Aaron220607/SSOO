#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(int argc, char * argv[]){
	if ( argc != 3){
		fprintf(stderr,"ERROR en el numero de argumentos\n");
		return EXIT_FAILURE;
	}
	printf("Primer caracter %c (proceso %d)\n",*++argv[0],getpid());
	fflush(stdout);
	return EXIT_SUCCESS;
}
