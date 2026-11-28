#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>

#define PATH_MAX 4096

void enlace(char *archivo, char *sufijo){
	char path_name[PATH_MAX+1];
	struct stat st;
	if((strlen(archivo) + strlen(sufijo)+2)>sizeof(path_name)){
		fprintf(stderr,"ERROR nombre %s.%s\n", archivo, sufijo);
		exit(EXIT_FAILURE);
	}
	sprintf(path_name,"%s.%s", archivo, sufijo);
	if(stat(archivo,&st)==-1){
		fprintf(stderr,"ERROR al obtemer los atributos %s\n", archivo);
		exit(EXIT_FAILURE);
	}
	if(S_ISDIR(st.st_mode)){
		fprintf(stderr,"ERROR %s es un directorio\n", archivo);
		exit(EXIT_FAILURE);
	}
	if ( S_ISREG(st.st_mode)){
		if ( link(archivo, path_name)==-1){
			fprintf(stderr,"ERROR al crear el enlace\n");
			exit(EXIT_FAILURE);
		}

	}
}

int main( int argc, char * argv[]){
	char *flag= "hard";
	while(--argc > 0 && (*++argv)[0]=='-'){
		flag = *argv + 1;
	}
	while( argc-- > 0 ){
		enlace(*++argv, flag);
	}
return EXIT_SUCCESS;
}
