#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>
////////////////////////////////////////////////////////////////
int get_file_info(char * name,  struct stat *info){
    if(stat(name , info))
        return -1;
    return 0;
}
////////////////////////////////////////////////////////////////
int file_reader (const char * name , char *content , size_t blksz){
    FILE *file;

    file=fopen(name,"r");
    if(!file)
        return -1;
    char buffer [blksz];
    size_t size;
    size_t total=0;
    do{
        size=fread(buffer,sizeof(char),sizeof(buffer)/sizeof(char),file);
        memcpy(content+total , buffer , size);
        total+=size;
    }while(size==blksz);

    fclose(file);
    return 0;
}
////////////////////////////////////////////////////////////////

int main (){
    FILE * file;
    char *name="data.txt";
    struct stat fileinfo;    
    if(get_file_info(name , &fileinfo)){
        fprintf(stderr, "Error in getting file info\n");
        goto error;
    }
    size_t file_size = fileinfo.st_blksize;
    char *file_content = malloc(file_size);
    if(file_reader(name,file_content,file_size)){
        fprintf(stderr, "Error in reading the file\n");
        goto error;
    }
    
    fwrite(file_content, sizeof(char), fileinfo.st_size, stdout);
    return 0;
error:
    free(file_content);
    return -1;
}

