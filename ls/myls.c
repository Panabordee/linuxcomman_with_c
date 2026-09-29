#include <stdio.h>
#include <string.h>
#include <dirent.h>

int main(int argc,char *argv[])
{
    int showall = 0;
    DIR *dirp;
    struct dirent *entry;
    dirp = opendir(".");
    if(argc > 1 && strcmp(argv[1],"-a") == 0)
    {
        showall = 1;
    }

    if (dirp == NULL)
    {
        perror("opendir");
        return 1;
    }

    while ((entry = readdir(dirp)) !=NULL)
    {
        
        if((showall == 0 && entry->d_name[0] == '.'))
        {
            continue;
        }
        printf("%s\n",entry->d_name);
        
    }

    closedir(dirp);
    return 0;
}
