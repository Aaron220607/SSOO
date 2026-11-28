#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

void cambiar ( FILE * f, int m, int M){
	int fuera = 0;
	int c;
	while((c=fgetc(f))!=EOF){
		if ( isspace(c)){
			fuera = 0;
		}
		else if ( fuera == 0){
			if ( isalpha(c)){
					if (m) c = tolower(c);
					if(M) c = toupper(c);
					}
					}
					putchar(c);
					}

}


int main ( int argc, char * argv []){
	char c ; 
	int m=0
	int M=0;
	char *archivo;
	FILE * f;
	while( --argc > 0 && (*++argv)[0] == '-'){
		while((c = *++argv[0])){
				switch(c){
				case 'm':
				if ( m !=0 || M != 0){
				fprintf(stderr,"OPCIONES IMCOMPATIBLEES\n");
				exit(EXIT_FAILURE);
				}
				m = 1;
				break;
				case 'M':
				if ( m != 0 || M != 0){
					fprintf(stderr,"OPCIONES IMCOMPATIBLES\n");
					exit(EXIT_FAILURE);
				}
				M = 1;
				break;
				default:
				fprintf(stderr,"OPCION ILEGAL %c \n", c);
				exit(EXIT_FAILURE);
				}
		}
	}
	if ( argc < 1){
		cambiar(stdin, m,M);
	}else{
		while(argc-->0){
			archivo = *argv++;
			if ( (f = fopen(archivo,"r"))==NULL){
				fprintf(stderr,"ERROR al abrir el archivo %s\n",archivo);
				exit(EXIT_FAILURE);
			}
			cambiar(f, m,M);
			fclose(f);
		}
	}
	return EXIT_SUCCESS;
}
