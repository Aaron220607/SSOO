#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <stdlib.h>

int main(int argc, char *argv[]){
	unsigned int permisos;
	if ( argc != 3 ){
		fprintf(stderr, "USO: %s <permisos en Octal> <nodo>\n" , argv[0]);
		return EXIT_FAILURE;
	}
	permisos = atoi(argv[1]);
if(chmod(argv[2],permisos)==-1){
	fprintf(stderr,"ERROR al camniar permisos de %s\n",argv[2]);
	return EXIT_FAILURE;
}
return EXIT_SUCCESS;
}


