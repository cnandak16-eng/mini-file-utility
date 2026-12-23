#include <stdio.h>
#include <string.h>
#include "fileutil.h"
int main(int argc,char* argv[]){
    if(argc<=2){
        fprintf(stderr,"insufficient arguments\n");
        return 1;
    }
    else if(argc==3){
        if(strcmp(argv[1],"read")==0){
            return file_read(argv[2]);
        }
        else if(strcmp(argv[1],"size")==0){
            return file_size(argv[2]);
        }
        else{
            fprintf(stderr,"invalid arguments\n");
            return 1;
        }
    }
    else if(argc==4){
        if(strcmp(argv[1],"copy")==0){
            return file_copy(argv[2],argv[3]);
        }
        else if(strcmp(argv[1],"append")==0){
            return file_append(argv[2],argv[3]);
        }
        else{
            fprintf(stderr,"invalid arguments\n");
            return 1;
        }
    }
    else if(argc==5){
        if(strcmp(argv[1],"extract")==0){
            return file_extract(argv[2],argv[3],argv[4]);
        }
        else{
            fprintf(stderr,"invalid arguments\n");
        }
    }
    else{
        fprintf(stderr,"invalid arguments\n");
        return 1;
    }
    return 0;
}