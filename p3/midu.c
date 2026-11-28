#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>

#define MAX_PATH 4096
void midu ( const char * path, long *counter){
DIR *d;
struct dirent * nodo;
struct stat st;
char path_name[MAX_PATH+1];
if((d = opendir(path))==NULL){
	fprintf(stderr, "ERROR al abrir %s\n", path);
	exit(EXIT_FAILURE);
}
while((nodo=readdir(d))!=NULL){
if(strcmp(nodo->d_name,".")==0 || strcmp(nodo->d_name,"..")==0){
	continue;
	}
if((strlen(path)+ strlen(nodo->d_name)+2)>sizeof(path_name)){
	fprintf(stderr,"ERROR %s/%s demasiado largo \n", path, nodo->d_name);
	continue;
}
sprintf(path_name, "%s/%s", path, nodo->d_name);
if(stat(path_name,&st)==-1){
	fprintf(stderr,"ERROR al obtener %s\n", path_name);
	exit(EXIT_FAILURE);
			}
if(S_ISREG(st.st_mode)){
		*counter = *counter + st.st_size;
		}else if (S_ISDIR(st.st_mode)){
			midu(path_name,counter);
		}
}
closedir(d);
}


int main ( int argc, char * argv[]){
	long counter = 0;
	if ( argc == 1){
		midu(".", &counter);
	}else{
		while(--argc>0){
			midu(*++argv, &counter);
		}
	}
	printf("%ld\n", counter);
	return EXIT_SUCCESS;
}

