#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <fcntl.h>

#define PERMS 0644
#define HIJO "hijo2"

int main ( int argc, char * argv[]){
	int i;
	int fd;
	int pid;
	int esperado = 0;
	char c;
	if( argc < 3 ){
		fprintf(stderr,"ERROR en el numero de argumentos\n");
		return EXIT_FAILURE;
	}
	if(mkfifo(argv[1],PERMS)!=0){
		fprintf(stderr,"ERROR al crear la tuberia %s\n",argv[1]);
		return EXIT_FAILURE;
	}
	if((fd = open(argv[1],O_RDWR))==-1){
		fprintf(stderr,"ERROR al abrir la tuberia %s\n",argv[1]);
		unlink(argv[1]);
		return EXIT_FAILURE;
	}
	for(i=0;i<argc-2;i++){
		switch(fork()){
			case -1:
				fprintf(stderr,"ERROR al crear el proceso\n");
				return EXIT_FAILURE;
			case 0:
				execl(HIJO,HIJO,argv[1],argv[2+i],NULL);
				fprintf(stderr,"ERROR al ejecutar %s \n", HIJO);
				return EXIT_FAILURE;
			default:
				break;
		}
	}
	for(i=0;i<argc-2;i++){
		if((pid=wait(NULL))==-1){
			fprintf(stderr,"ERROR al esperar un hijo\n");
			continue;
		}else{
			++esperado;
		}
	}
	for(i=0;i<esperado;i++){
		if(read(fd,&c,1)>0){
			printf("Primer caracter recibido %c\n",c);
		}
	}
	unlink(argv[1]);
	close(fd);
	return EXIT_SUCCESS;
}



