#include <stdio.h>
#include <sys/types.h>
#include <dirent.h>
#include <stdlib.h>
#include <linux/limits.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
    DIR *dir = NULL;
    struct dirent *ptr;
    char cwd[PATH_MAX];
    char absPath[PATH_MAX];

    if (argc != 3)
    {
        printf("Usage: %s <directory_name> <file_name>\n", argv[0]);
        return -1;
    }

    dir = opendir(argv[1]);
    if (dir == NULL)
    {
        printf("%s\n", strerror(errno));
        return -1;
    }

    if (getcwd(cwd, sizeof(cwd)) == NULL)
    {
        perror("getcwd");
        closedir(dir);
        return -1;
    }

    while ((ptr = readdir(dir)) != NULL)
    {
        if (strcmp(ptr->d_name, argv[2]) == 0)
        {
            snprintf(absPath, sizeof(absPath),
                     "%s/%s/%s", cwd, argv[1], argv[2]);

            printf("Found the file\n");
            printf("Absolute Path : %s\n", absPath);

            closedir(dir);
            return 0;
        }
    }

    printf("File not found\n");
    closedir(dir);
    return 0;
}
