#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#define MAX_PATH 4096

void fileCounter(const char *path, int *counter){
	DIR *d;
	struct dirent * nodo;
	struct stat st;
	char path_name [ MAX_PATH +1];
	if((d = opendir(path))==NULL){
		fprintf(stderr, "ERROR al abrir %s\n",path);
		exit(EXIT_FAILURE);
	}
	while((nodo = readdir(d))!=NULL){
		if(strcmp(nodo->d_name, ".")==0 || strcmp(nodo->d_name, "..") == 0){
			continue;
		}
		if((strlen(path) + strlen(nodo->d_name) +2) > sizeof(path_name)){
			fprintf(stderr,"ERROR %s/%s es demasiado largo\n", path, nodo->d_name);
			continue;
		}
		sprintf(path_name,"%s/%s",path,nodo->d_name);
		if(stat(path_name,&st)==-1){
			fprintf(stderr,"ERROR en %s\n", path_name);
		}
		if(S_ISREG(st.st_mode)){
			*counter = *counter + 1;
		}else if(S_ISDIR(st.st_mode)){
				fileCounter(path_name, counter);
				}
	}
	closedir(d);


}
int main( int argc, char * argv[]){
	int i;
	int counter = 0;
	if ( argc < 2){
		fprintf(stderr, "ERROR uso %s <directorios> \n", argv[0]);
		return EXIT_FAILURE;
	}
	for( i = 1; i<argc;i++){
		fileCounter(argv[i], &counter);
		printf("%s: %d\n", argv[i], counter);
		counter = 0;
	}
	return EXIT_SUCCESS;
}
