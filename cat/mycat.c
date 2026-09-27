#include <stdio.h>
#include <errno.h>
#include <string.h>
int openfile(char *filename)
{
    FILE *fp;
    fp = fopen(filename, "r");
    int c;
    int error;
    if (fp == NULL)
    {
        fprintf(stderr,"cat: %s: %s\n", filename,strerror(errno));
        error = 1;
        return error;
    }
    else{
        while((c = fgetc(fp))!= EOF)
            printf("%c",c);
        fclose(fp);
        error = 0;
    }
    return error;
}
int main(int argc,char *argv[])
{
    int result = 0;
    int fail = 0;
    if(argv[1] == NULL){
        fprintf(stderr,"Error no argv");
    }
    else{
        for(int i = 1 ; i < argc ; i++){
        result = (openfile(argv[i]));
        if(result == 1){
            fail = 1;
        }
        }
    }
    return fail;

}


