#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>

int main(int argc, char * argv[]){
	unsigned int perms;
	if ( argc !=3){
		fprintf(stderr,"ERROR en el numero de argumentos\n");
		exit(EXIT_FAILURE);
	}
	if(sscanf(argv[1],"%o",&perms)!=1){
		fprintf(stderr,"ERROR en los permisos del argumento, %s\n",argv[1]);
		exit(EXIT_FAILURE);
	}
	if(mkfifo(argv[2],perms)!=0){
		fprintf(stderr,"ERROR al crear la tuberia %s\n",argv[2]);
		exit(EXIT_FAILURE);
	}
	return EXIT_SUCCESS;
}
