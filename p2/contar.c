
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>


void  contar ( FILE *fp, int d, int a, int *total){
	int c;
	int dentro = 0;
	while((c = fgetc(fp))!=EOF){
		if (isspace(c)){
			dentro = 0;
		}else if (dentro ==0){
			dentro = 1;
			if ((!a && !d) || ( d && isdigit(c)) || (  a && isalpha(c))){
				(*total)++;
			}
		}
	}

}

int main(int argc, char * argv[]){
	FILE *f;
	char c;
	int d = 0;
	int a = 0;
	char *archivo;
	int total = 0;
	while((--argc>0 && (*++argv)[0]== '-')){
		while((c = *++argv[0])){
			switch(c){
				case 'a':
					a = 1;
					break;
				case 'd':
					d = 1;
					break;
				default:
					fprintf(stderr,"Opcion no valida%c\n",c);
					exit(EXIT_FAILURE);
			}
		}
	}
	if(argc<1){
		contar(stdin,d,a,&total);
	}else{
		while(argc-->0){
			archivo = *argv++;
			if ( (f=fopen(archivo,"r"))==NULL){
				fprintf(stderr,"ERROR al abrir el archivo %s\n", archivo);
				exit(EXIT_FAILURE);
			}
			contar(f,d,a,&total);
			fclose(f);
		}
	}
	printf("%d\n",total);
	return EXIT_SUCCESS;
}

