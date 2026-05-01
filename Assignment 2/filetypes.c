#include <stdio.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/stat.h>
#include <dirent.h>

int main(int argc, char *argv[])
{
    DIR *dp = NULL;
    struct stat stats;
    struct dirent *ptr = NULL;
    int iRet = 0;

    if (argc != 2)
    {
        printf("Usage: %s <directory_name>\n", argv[0]);
        return -1;
    }

    dp = opendir(argv[1]);
    if (dp == NULL)
    {
        printf("%s\n", strerror(errno));
        return -1;
    }

    /* Change working directory to target directory */
    if (chdir(argv[1]) != 0)
    {
        perror("chdir");
        closedir(dp);
        return -1;
    }

    while ((ptr = readdir(dp)) != NULL)
    {
        /* Skip . and .. */
        if (strcmp(ptr->d_name, ".") == 0 ||
            strcmp(ptr->d_name, "..") == 0)
        {
            continue;
        }

        iRet = lstat(ptr->d_name, &stats);
        if (iRet == -1)
        {
            printf("ERROR OCCURRED : %s\n", strerror(errno));
            continue;
        }

        if (S_ISBLK(stats.st_mode))
            printf("%s : Block Device\n", ptr->d_name);
        else if (S_ISCHR(stats.st_mode))
            printf("%s : Character Device\n", ptr->d_name);
        else if (S_ISDIR(stats.st_mode))
            printf("%s : Directory\n", ptr->d_name);
        else if (S_ISREG(stats.st_mode))
            printf("%s : Regular File\n", ptr->d_name);
        else if (S_ISSOCK(stats.st_mode))
            printf("%s : Socket\n", ptr->d_name);
        else if (S_ISFIFO(stats.st_mode))
            printf("%s : Pipe (FIFO)\n", ptr->d_name);
        else if (S_ISLNK(stats.st_mode))
            printf("%s : Symbolic Link\n", ptr->d_name);
        else
            printf("%s : Other File\n", ptr->d_name);
    }

    closedir(dp);
    return 0;
}
