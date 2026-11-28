#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define WAIT_SECS 1
#define MAXBUFFER 256

int main( int argc, char *argv[]){
	char buffer [MAXBUFFER];
	int fd;
	int n;

	if ( argc != 2){
		fprintf(stderr,"ERROR en el numero de argumentos\n");
		exit(EXIT_FAILURE);
	}
	if((fd = open(argv[1],O_RDONLY))==-1){
		fprintf(stderr,"ERROR al abrir el pipe %s\n",argv[1]);
		exit(EXIT_FAILURE);
	}
	while((n=read(fd,buffer,sizeof(buffer)))>=0){
		if(n==0){
			sleep(WAIT_SECS);
		}else if ( write(1,buffer,n)!=n){
			fprintf(stderr,"Error al escribir\n");
			exit(EXIT_FAILURE);
		}
	}
	return EXIT_FAILURE;
}
