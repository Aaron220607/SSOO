#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

int main ( int argc, char * argv[]){
	int fd;
	if( argc < 3 ){
		fprintf(stderr,"ERROR en el numero de argumentos\n");
		exit(EXIT_FAILURE);

	}
	if ((fd = open(argv[1],O_RDONLY))==-1){
		fprintf(stderr,"ERROR al abrir %s\n",argv[1]);
		exit(EXIT_FAILURE);
	}
	close(0);
	if ( dup(fd)!=0){
		fprintf(stderr,"ERROR duplicar la entrada estandar\n");
		exit(EXIT_FAILURE);
	}
	close(fd);
	execvp(argv[2],&argv[2]);
	fprintf(stderr,"ERROR al ejecutar %s\n",argv[2]);
	exit(EXIT_FAILURE);
}
