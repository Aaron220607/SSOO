#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>


void eliminar(FILE *f, int n){
	int c;
	int prev = EOF;
	int cuenta = 0;
	int i;
	while((c = fgetc(f))!=EOF){
		if(c==prev){
			cuenta++;
		}else{
			if(cuenta < n){
			for(i=0;i<cuenta;i++){
				putchar(prev);
			}
			}
			prev = c;
			cuenta = 1;
		}
	}
	if(cuenta<n){
		for(i=0;i<cuenta;i++){
			putchar(prev);
		}
	}

}

int main (int argc, char * argv[]){
	FILE *f;
	int n = 0;
	char c;
	char *archivo;

	while(--argc > 0 && (*++argv)[0]=='-'){
		while((c=*++argv[0])){
			if (isdigit(c)){
				n = atoi(argv[0]);
				argv[0] = argv[0] + strlen(argv[0])-1;
				if ( n < 0){
					fprintf(stderr,"ERROR debe ser %d positivo\n",n);
					exit(EXIT_FAILURE);
				}
			}else{
				fprintf(stderr,"ERROR opcion no valida %c\n", c);
				exit(EXIT_FAILURE);
			}
		}
	}
	if(argc<1){
		eliminar(stdin,n);
	}else{
		while(argc-- > 0 ){
			archivo = *argv++;
			if((f = fopen(archivo,"r"))==NULL){
				fprintf(stderr,"ERROR al abrir el archivo %s \n", archivo);
				exit(EXIT_FAILURE);
			}
			eliminar(f,n);
			fclose(f);
		}
	}
	return EXIT_SUCCESS;
}


