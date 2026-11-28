#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define HIJO "hijo2"
#define PERMISOS 0644

int main ( int argc, char * argv[]){
	int i;
	int fd;
	int pid;
	if (argc < 3 ){
		fprintf(stderr,"ERROR en el numero de argumentos\n");
		return EXIT_FAILURE;
	}
	if(mkfifo(argv[1], PERMISOS)!=0){
		fprintf(stderr,"ERROR al crear la tuberia %s\n",argv[1]);
		return EXIT_FAILURE;
	}
	if((fd=open(argv[1],O_RDWR))==-1){
		fprintf(stderr,"ERROR al abrir la tuberia\n");
		unlink(argv[1]);
		return EXIT_FAILURE;
	}
	for ( i = 0; i<argc-2;i++){
		switch(fork()){
			case -1:
				fprintf(stderr,"ERROR al crear los procesos hijos\n");
				unlink(argv[1]);
				return EXIT_FAILURE;
			case 0:
				close(1);
				if(dup(fd)!=1){
					fprintf(stderr,"ERROR al duplicar\n");
					return EXIT_FAILURE;
				}
				execl(HIJO,HIJO,argv[1],argv[i+2],NULL);
				fprintf(stderr,"ERROR al ejecutar %s\n",HIJO);
				return EXIT_FAILURE;
		}
	}
	for( i = 0;i<argc-2;i++){
		if((pid=wait(NULL))==-1) {
			fprintf(stderr,"ERROR en el proceso %d\n",pid);
			continue;
		}
		printf("FIN del proceso %d\n",pid);
	}
	close(fd);
	unlink(argv[1]);
	return EXIT_SUCCESS;
}
