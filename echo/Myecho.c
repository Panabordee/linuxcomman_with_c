#include <stdio.h>
#include <string.h>

char flag[] = "-n";
void PrintArgv(int num,int count,char *argv[]){
    for (int i = num ; i < count ; i ++){
        if (i == count - 1){
            printf("%s",argv[i]);
        }
        else {
            printf("%s ",argv[i]);
        }
    }
}

int main(int argc,char *argv[]){
    if (argv[1] == NULL){
        printf("\n");
    }
    else{
        if (!strcmp(argv[1],flag)){   
            PrintArgv(2,argc,argv);
        }
        else{
            PrintArgv(1,argc,argv);
            printf("\n");
        }
    }
    return 0;
}

