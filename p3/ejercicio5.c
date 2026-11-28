#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

#define MAX_PATH 4096
void listDirectorys(const char * path){
	DIR * d;
	struct dirent * nodo;
	struct stat st;
	char pathname[MAX_PATH+1];
		
	if((d=opendir(path))==NULLi){
		fprintf(stderr,"ERROR en al abrir el directorio %s\n",path);
		exit(EXIT_FAILURE);
	}
	while((nodo = readdir(d))!=NULL){
		if((strlen(path)+strlen(nodo->d_name)+2)>sizeof(pathname)){
			fprintf(stderr,"ERROR %s/%s es demasido largo",path,nod->d_name):;
			exit(EXIT_FAILURE);
		}
		sprintf(pathname,"%s/%s",path,nodo->d_name);
		printf("%s",pathname);
		if((stat(pathname,&st)==-1)){
			fprintf(stderr,"ERROR en %s\n",nodo->d_name);
			exit(EXIT_FAILURE);
		}else{
			if(S_ISDIR(st.st_mode)){
				}else{
				printf("%s\n",path);
				}


		}
	closedir(d);
}
}

int main( int argc, char * argv[]){
	if ( argc != 2){
		fprintf(stderr,"ERROR uso %s <directorio",argv[0]);
		exit(EXIT_FAILURE);
	}
	listDirectorys(argv[1]);
	return EXIT_SUCCESS;
}
