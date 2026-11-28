#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define PERMS 0664

int main ( int argc, char * argv[]){
	int fd;
	if(argc<3){
		fprintf(stderr,"ERROR en el numero de argumentos\n");
		exit(EXIT_FAILURE);
	}
	if((fd = open(argv[1],O_WRONLY|O_CREAT|O_TRUNC, PERMS))==-1){
		fprintf(stderr,"ERROR al abrir %s\n",argv[1]);
		exit(EXIT_FAILURE);
	}
	close(1);
	if(dup(fd)!=1){
		fprintf(stderr,"ERROR al duplicar el descriptor\n");
		exit(EXIT_FAILURE);
	}
	close(fd);
	execvp(argv[2],&argv[2]);
	fprintf(stderr,"ERROR al ejecutar %s\n",argv[2]);
	return EXIT_FAILURE;
}
