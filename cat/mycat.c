#include <stdio.h>
#include <errno.h>
#include <string.h>
void opensteam(FILE *filename,int numberline);
int openfile(char *filename,int numberline)
{
    FILE *fp;
    fp = fopen(filename, "r");
    int error = 0;
    if (fp == NULL){
        int saved_errno = errno;
        fflush(stdout);
        fprintf(stderr,"cat: %s: %s\n", filename,strerror(saved_errno));
        error = 1;
        return error;
    }
    else{
        opensteam(fp,numberline);
        fclose(fp);
    }
    return error;
}

void opensteam(FILE *filename,int numberline){
    int c;
    static int line_number = 1;
    static int at_line_start = 1;
    while((c = fgetc(filename))!= EOF)
    {
        if(numberline == 1 && at_line_start == 1){
            printf("%6d\t", line_number);
            line_number++;
            at_line_start = 0;
        }
        printf("%c",c);
            if (c == '\n') {
                at_line_start = 1;
            }
    } 
}

int main(int argc,char *argv[])
{       
    int result = 0;
    int fail = 0;
    int numberline = 0;
    int input_seen = 0;
    char dash[] = "-";
    char flag[] = "-n";
    if(argv[1] == NULL){
        opensteam(stdin,0);
    }
    else{
        for(int i = 1 ; i < argc ; i++)
        {
            if(strcmp(argv[i],dash) == 0){
                input_seen = 1;
                opensteam(stdin,numberline);
            }
            else if(strcmp(argv[i],flag) == 0){
                numberline = 1;
            }
            else
            {
                result = openfile(argv[i],numberline);
                input_seen = 1;
                if(result == 1)
                {
                    fail = 1;
                }
            }
        }
        if(input_seen == 0)
        {
            opensteam(stdin,numberline);
        }
    }
    return fail;

}


