#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>


int main (){
    FILE * file;
    char *name="data.txt";
    
    struct stat fileinfo;
    
    if(stat(name,&fileinfo) == -1){
        fprintf(stderr , "Error in grtting file info.\n");
        exit(1);
    }
    
    size_t file_size = fileinfo.st_size;
    char *file_content = malloc(file_size);
    
    file=fopen(name,"r");
    if(!file){
        fprintf(stderr,"Error in opening file.\n");
        exit(1);
    }
    
    char buffer [fileinfo.st_blksize];
    size_t size;
    size_t total=0;
    do{
        size=fread(buffer,sizeof(char),sizeof(buffer)/sizeof(char),file);
        memcpy(file_content+total , buffer , size);
        total+=size;
    }while(size==4096);

    fclose(file);
    free(file_content);
    return 0;
}

