#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <dirent.h>

#define MAX_PATH 4096

void sumaRecursiva(const char * path, int *suma){
DIR *d;
struct dirent *nodo;
struct stat st;
char path_name[MAX_PATH+1];

if(( d = opendir(path))==NULL){
	fprintf(stderr, "ERROR al abrir %s\n",path);
	exit(EXIT_FAILURE);
}
while((nodo=readdir(d))!=NULL){
	if(strcmp(nodo->d_name,".") == 0 || strcmp(nodo->d_name, "..")==0){
		continue;
	}
	if((strlen(path) + strlen(nodo->d_name)+2)>sizeof(path_name)){
		fprintf(stderr,"ERROR %s/%s demasiado largo\n", path, nodo->d_name);
		continue;
	}
	sprintf(path_name,"%s/%s", path, nodo->d_name);
	if(stat(path_name,&st) == -1){
		fprintf(stderr, "ERROR al obtener los atributos de %s\n", path_name);
		exit(EXIT_FAILURE);
	}
	if(S_ISREG(st.st_mode)){
		*suma = *suma + st.st_size;
	}else if(S_ISDIR(st.st_mode)){
		*suma = *suma + st.st_size;
		sumaRecursiva(path_name, suma);
	}
}
closedir(d);

}


int main(int argc, char * argv[]){
	int suma = 0;
	int size;
	if( argc < 3 ){
		fprintf(stderr, "ERROR USO: %s <numero> <lista directorios>\n ",argv[0]);
		return EXIT_FAILURE;
	}
	if(argv[1][0] == '-'){
		size = atoi(++argv[1]);
		argv++;
		argc--;
	}else{
		fprintf(stderr, "ERROR formato -n \n");
		return EXIT_FAILURE;
	}
		while(--argc>0){
			sumaRecursiva(*++argv,&suma);
			if(suma > size){
				printf("%s: %d\n", *argv, suma);
			}
		}
	return EXIT_SUCCESS;
}

