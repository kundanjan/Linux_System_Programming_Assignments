#include <stdio.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <dirent.h>

int main(int argc, char *argv[])
{
    DIR *dp = NULL;
    struct dirent *ptr = NULL;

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

    while ((ptr = readdir(dp)) != NULL)
    {
        /* Skip . and .. */
        if (strcmp(ptr->d_name, ".") == 0 ||
            strcmp(ptr->d_name, "..") == 0)
        {
            continue;
        }

        printf("%s\n", ptr->d_name);
    }

    closedir(dp);
    return 0;
}
