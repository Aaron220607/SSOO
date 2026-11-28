#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int pariedad ( FILE *fp, int par, int impar){
int longitud = 0;
int total = 0;
int c;
while((c=fgetc(fp))!=EOF){
if(isspace(c)){
	if ( longitud > 0){
		if((!par && !impar) || (par && longitud % 2 ==0) || ( impar && longitud % 2 !=0)){
			total++;
		}
	}
	longitud = 0;
}else{
	longitud++;
}
}
 if (longitud > 0) {
        if ((!par && !impar) ||
            (par && longitud % 2 == 0) ||
            (impar && longitud % 2 != 0)) {
            total++;
        }
    }
return total;
}

int main ( int argc, char * argv[]){
	int par = 0;
	int impar = 0;
	char c;
	FILE *f;
	char *archivo;
	while( --argc>0 && (*++argv)[0] == '-'){
		while((c=*++argv[0])){
			switch(c){
				case 'p':
					if ( par !=0 || impar !=0){
						fprintf(stderr,"ERROR opciones unicas\n");
						exit(EXIT_FAILURE);
					}
					par = 1;
					break;
				case 'i':
					if ( par != 0 || impar !=0){
						fprintf(stderr,"ERROR opciones unicas\n");
						exit(EXIT_FAILURE);
					}
					impar = 1;
					break;
				default:
				fprintf(stderr,"OPCION ILEGAL %c\n",c);
			exit(EXIT_FAILURE);
			}
		}
	}
if ( argc <1){
pariedad(stdin,par,impar);
}else{
	while(argc-->0){
		archivo = *argv++;
		if((f=fopen(archivo,"r"))==NULL){
			fprintf(stderr,"ERROR al abrir el arhivo%s\n",archivo);
			exit(EXIT_FAILURE);
		}
		printf("%d\n",pariedad(f,par,impar));
		fclose(f);
	}
}
return EXIT_SUCCESS;
}
