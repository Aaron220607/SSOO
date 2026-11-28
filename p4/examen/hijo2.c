#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

int main(int argc, char * argv[]){
	int fd;
	char c;
	if(argc != 3 ){
		fprintf(stderr,"ERROR en el numero de argumentos\n");
		return EXIT_FAILURE;
	}
	if((fd=open(argv[1],O_WRONLY))==-1){
		fprintf(stderr,"ERROR al abrir la tuberia %s\n",argv[1]);
		return EXIT_FAILURE;
	}
	c = *argv[2];
	if(write(fd,&c,1)==-1){
		fprintf(stderr,"ERROR en la escritura del caracter\n");
		close(fd);
		return EXIT_FAILURE;
	}
	close(fd);
	return EXIT_SUCCESS;
}
