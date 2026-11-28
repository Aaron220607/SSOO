#define _POSIX_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>

int main(int argc, char *argv[]){
	int n;
	n = getppid();
	if(kill(n,SIGINT)==-1){
			fprintf(stderr,"ERROR al enviar la señal\n");
			return EXIT_FAILURE;
			}
	pause();
			printf("Señal enviada al proceso padre\n");
			return EXIT_SUCCESS;
}


