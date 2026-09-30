#include <stdio.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
int shouldShow(const char *entry_name, int showall);
int printEntry(const char *entry_name, int showstat);
int main(int argc,char *argv[])
{
    int showall = 0;
    int showstat = 0;
    DIR *dirp;
    struct dirent *entry;
    dirp = opendir(".");
    if(argc > 1 && strcmp(argv[1],"-a") == 0)
    {
        showall = 1;
    }
    if(argc > 1 && strcmp(argv[1],"-l") == 0)
    {
        showstat = 1;
    }

    if (dirp == NULL)
    {
        perror("opendir");
        return 1;
    }

    while ((entry = readdir(dirp)) !=NULL)
    {
        if(shouldShow(entry->d_name, showall) == 0)
        {
            continue;
        }
        if(printEntry(entry->d_name, showstat) == 1)
        {
            continue;
        }
        
    }
    closedir(dirp);
    return 0;
}

int shouldShow(const char *entry_name, int showall)
{
    if((showall == 0 && entry_name[0] == '.' ))
    {
        return 0;
    }
    else
    {
        return 1;
    }

}
int printEntry(const char *entry_name, int showstat)
{
struct stat info;
    if((showstat == 1))
    {
        if(stat(entry_name,&info) == -1)
        {
            perror("stat");
            return 1 ;
        }
        printf("%s %ld\n", entry_name, info.st_size);
        return 0;
    }
    else
    {
        printf("%s\n", entry_name);        
        return 0 ;
    }
}
