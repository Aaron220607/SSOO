#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <dirent.h>
#include <sys/types.h>
#include <unistd.h>

#define MAX_PATH 4096
void buscarArchivos(int tamano, const char *path){
DIR *d;
struct dirent *nodo;
struct stat st;
char path_name[MAX_PATH+1];
if((d=opendir(path))==NULL){
	fprintf(stderr,"ERROR al abrir %s\n",path);
	exit(EXIT_FAILURE);
}
while((nodo = readdir(d))!=NULL){
	if(strcmp(nodo->d_name,".")==0 || strcmp(nodo->d_name, "..")==0){
		continue;
	}
	if((strlen(path)+strlen(nodo->d_name)+2)>sizeof(path_name)){
			fprintf(stderr,"Denasiado largo %s/%s",path,nodo->d_name);
			continue;
			}
			sprintf(path_name,"%s/ %s",path,nodo->d_name);
			if(stat(path_name,&st)==-1){
			fprintf(stderr,"ERROR al obtener %s\n",path);
			exit(EXIT_FAILURE);
			}
			if(S_ISDIR(st.st_mode)){
			buscarArchivos(tamano,path_name);
			}else if (S_ISREG(st.st_mode) && st.st_size > tamano){
			printf("%s/%ld\n", path_name,st.st_size);
			}

}
closedir(d);
}
int main(int argc, char * argv[]){
	long int tamano;
	if(argc != 3){
		fprintf(stderr,"ERROR USO: %s <numero> <directorio>\n",argv[0]);
		return EXIT_FAILURE;
	}
	tamano =atoi( argv[1]);
	if(tamano<0){
		fprintf(stderr,"ERROR %ld debe ser positivo\n",tamano);
		return EXIT_FAILURE;
	}
	buscarArchivos(tamano,argv[2]);
	return EXIT_SUCCESS;
}
	
