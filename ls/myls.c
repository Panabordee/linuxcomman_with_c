#include <stdio.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
//define funtion
int shouldShow(const char *entry_name, int showall);
int printEntry(const char *entry_name, int showstat);
void printPermissions(mode_t mode);
void printFileType(mode_t mode);

//main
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

// -a falg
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

// -l flag
int printEntry(const char *entry_name, int showstat)
{
struct stat info;
    if((showstat == 1))
    {
        if(lstat(entry_name,&info) == -1)
        {
            perror("stat");
            return 1 ;
        }
        printFileType(info.st_mode);
        printPermissions(info.st_mode);
        printf(" ");
        printf("%s %ld\n", entry_name, info.st_size);
        return 0;
    }
    else
    {
        printf("%s\n", entry_name);        
        return 0 ;
    }
}

//print permission
void printPermissions(mode_t mode)
{
mode_t flags[9] = {
S_IRUSR, S_IWUSR, S_IXUSR,
S_IRGRP, S_IWGRP, S_IXGRP,
S_IROTH, S_IWOTH, S_IXOTH
};
char symbols[9] = {
    'r', 'w', 'x',
    'r', 'w', 'x',
    'r', 'w', 'x'
};
for (int i = 0; i < 9; i++)
{
    if ((mode & flags[i]) != 0)
    {
        printf("%c", symbols[i]);
    }
    else
    {
        printf("-");
    }
}
}

//print file type
void printFileType(mode_t mode)
{
    if (S_ISDIR(mode))
    {
        printf("d");
    }
    else if (S_ISLNK(mode))
    {
        printf("l");
    }
    else
    {
        printf("-");
    }
}