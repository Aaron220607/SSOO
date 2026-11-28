#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>


void eliminar(FILE *f1,int n);

int main ( int argc, char * argv[]){
	char c;
	int n = 10;
	FILE *f1;
	char *archivo;
	while(--argc>0 && (*++argv)[0]=='-'){
		while((c=*++argv[0])){
			if(isdigit(c)){
				n = atoi(argv[0]+1);
				if(n<0){
					fprintf(stderr,"ERROR el numero %d debe ser positvo",n);
					exit(EXIT_FAILURE);
				}
			}else{	fprintf(stderr,"ERROR opcion ilegal %c ",c);
					exit(EXIT_FAILURE);
			}
		}
	}
	if(argc<1){
		eliminar(stdin,n);
	}else{
		while(argc-->0){
			archivo = *argv++;
			if((f1 = fopen(archivo,"r"))==NULL){
				fprintf(stderr,"ERROR al abrir el archivo %s ",archivo);
				exit(EXIT_FAILURE);
			}
			eliminar(f1,n);
			fclose(f1);
		}
	}
	return EXIT_SUCCESS;
}

