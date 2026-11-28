#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>



int main(int argc, char *argv[]){
	char c;
	if(argc != 2){
		fprintf(stderr,"EROR en el numerpo de argumentos\n");
		return EXIT_FAILURE;
	}
	c = *argv[1];
	putchar(c);
	return EXIT_SUCCESS;
}

