#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

void contar_inicial( FILE *f , int m, int M, int *total){
	int c;
	int fuera = 0;
	while((c = fgetc(f))!=EOF){
		if(isspace(c)){
			fuera = 0;
		}else if ( fuera ==0){
			fuera = 1;
			if(isalpha(c)){
				if((m && islower(c)) && (M && isupper(c))){
					(*total)++;
				}
			}
		}
}
}
int main ( int argc, char * argv[]){
	int m = 0;
	int M = 0;
	char c;
	FILE *f;
	int total = 0;
	char * archivo ;
	while( --argc > 0 && (*++argv)[0] == '-'){
		while((c = *++argv[0])){
			switch(c){
				case 'm':
					if ( m != 0 || M != 0){
						fprintf(stderr,"ERROR opciones incompatibles\n");
						exit(EXIT_FAILURE);
					}
					m = 1;
					break;
				case 'M':
					if ( m != 0 || M !=0){
						fprintf(stderr,"ERROR opciones incompatibles\n");
						exit(EXIT_FAILURE);
					}
					M = 1;
					break;
				default:
					fprintf(stderr,"ERROR opcion no valida %c\n",c);
					exit(EXIT_FAILURE);
			}
		}
	}
	if ( M == 0 && m == 0){
		m = 1;
	}
	if( argc <1){
		contar_inicial(stdin,m,M,&total);
	}else{
		while(argc-->0 ){
			archivo = *argv++;
			if(( f = fopen(archivo,"r"))==NULL){
					fprintf(stderr,"ERROR al abrir el archivo %s\n", archivo);
					exit(EXIT_FAILURE);
					}
			contar_inicial(f,m,M,&total);
			fclose(f);
		}
	}
	printf("Palabras: %d\n",total);
	return EXIT_SUCCESS;
}
	


