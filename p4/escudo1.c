#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

int main (int argc, char * argv[]){
	int num;
	if (  argc != 2 ) {
		fprintf(stderr,"ERROR %s <signal_number>\n",argv[0]);
		exit(EXIT_FAILURE);
	}
	if (( num = atoi(argv[1])) <= 0){
		fprintf(stderr,"ERROR en e numero\n");
		exit(EXIT_FAILURE);
	}
	if((signal(num,SIG_IGN))==SIG_ERR){
		fprintf(stderr,"ERROR en la señal \n");
		exit(EXIT_SUCCESS);
	}
	while(1);
return EXIT_SUCCESS;
}
