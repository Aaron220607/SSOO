#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>

#define MAXPATH 4096
void mayor(const char * path, int * t_mayor, char *nombreLargo){
	DIR *d;
	struct dirent *nodo;
	struct stat st;
	char path_name[MAXPATH+1];
	int size_actual;
	if((d = opendir(path))==NULL){
		fprintf(stderr, "No se pudo abrir %s\n", path);
	}else{
		while((nodo = readdir(d))!=NULL){
			if(strcmp(nodo->d_name,".")==0 || strcmp(nodo->d_name,"..")==0){
				continue;
			}
			if((strlen(path)+strlen(nodo->d_name)+2)>sizeof(path_name)){
				fprintf(stderr,"ERROR %s/%s demasiado largo\n", path, nodo->d_name);
				continue;
			}
			sprintf(path_name,"%s/%s", path,nodo->d_name);
			size_actual = strlen(nodo->d_name);
			if(stat(path_name,&st)==-1){
				fprintf(stderr,"ERROR al obtener %s\n", path_name);
				continue;
			}
			if(S_ISREG(st.st_mode)){
				if(size_actual>= *t_mayor){
					*t_mayor = size_actual;
					sprintf(nombreLargo,"%s",path_name);
				}
			}else if (S_ISDIR(st.st_mode)){
				mayor(path_name, t_mayor,nombreLargo);
			}
		}
		closedir(d);
	}
}


int main( int argc, char * argv[]){
	int i;
	int t_mayor = -1;
	char nombreLargo[MAXPATH+1];
	if ( argc <2 ){
		fprintf(stderr, "ERROR. USO: %s <lista_directorios> \n", argv[0]);
		return EXIT_FAILURE;
	}
	for ( i = 1; i<argc; i++){
		mayor(argv[i],&t_mayor,nombreLargo);
		printf("%s:%d\n", nombreLargo, t_mayor);
		t_mayor= -1;

	}
	return EXIT_SUCCESS;
}
