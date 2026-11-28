#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>


#define MAX_PATH 4096
void  ocultos ( int n, const char * path){
DIR *d;
struct dirent *nodo;
struct stat st;
char pathname[MAX_PATH+1];
if((d = opendir(path))==NULL){
	fprintf(stderr, "ERROR al abrir %s\n",path);
	exit(EXIT_FAILURE);
}
while((nodo = readdir(d))!=NULL){
	if(strcmp(nodo->d_name, ".") == 0 || strcmp(nodo->d_name, "..")==0){
			continue;
			}
			if((strlen(path)+strlen(nodo->d_name)+2)>sizeof(pathname)){
			fprintf(stderr,"Supera la longitud %s/%s",path, nodo->d_name);
			continue;
			}
			sprintf(pathname, "%s/%s",path, nodo->d_name);
			if(stat(pathname,&st)==-1){
			fprintf(stderr,"ERROR al obtener los atributos de %s\n",pathname);
			exit(EXIT_FAILURE);
			}
			if(S_ISREG(st.st_mode) && st.st_size > n && nodo->d_name[0]=='.'){
			printf("%s\n",pathname);
			}else if (S_ISDIR(st.st_mode)){
				ocultos(n,pathname);
				}
				}
				closedir(d);
				

}


int main(int argc, char * argv[]){
	long int size;
	if ( argc !=3){
		fprintf(stderr,"ERROR: USO %s <n> <directorio>\n",argv[0]);
		return EXIT_FAILURE;
	}
	size = atoi(argv[1]);
			if(size<0){
			fprintf(stderr, "ERROR %s debe ser postivo \n", argv[1]);
			return EXIT_FAILURE;
			}
			ocultos(size,argv[2]);
			return EXIT_SUCCESS;
			}
