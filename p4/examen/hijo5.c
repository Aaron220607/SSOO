#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <fcntl.h>
#include <sys/wait.h>

void manejador(int num){
	char c;
	c = (getpid()%25 + 'A');
	printf("REcibida la señal %d, finalizando procesos %d:%c\n",num,getpid(),c);
	exit( EXIT_FAILURE);
}
int main(int argc, char * argv[]){
	if(argc!=1){
		fprintf(stderr,"ERROR en el numero de argumentos\n");
				return EXIT_FAILURE;
				}
	if(signal(SIGINT,manejador)==SIG_ERR){
		fprintf(stderr,"ERROR en la manipulacion de la señal\n");
		return EXIT_FAILURE;
		}
while(1);
}

