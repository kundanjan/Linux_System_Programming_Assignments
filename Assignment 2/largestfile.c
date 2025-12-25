#include <stdio.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/stat.h>
#include <dirent.h>
#include <linux/limits.h>

int main(int argc, char *argv[])
{
    DIR *dp = NULL;
    struct stat stats;
    struct dirent *ptr = NULL;

    off_t largest = 0;
    char largest_file_name[NAME_MAX] = {0};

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

    /* Change working directory */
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
            continue;

        if (lstat(ptr->d_name, &stats) == -1)
        {
            perror("lstat");
            continue;
        }

        if (S_ISREG(stats.st_mode) && stats.st_size >= largest)
        {
            largest = stats.st_size;
            strcpy(largest_file_name, ptr->d_name);
        }
    }

    closedir(dp);

    if (largest_file_name[0] != '\0')
    {
        printf("Largest File : %s\n", largest_file_name);
        printf("Size         : %ld bytes\n", largest);
    }
    else
    {
        printf("No regular files found\n");
    }

    return 0;
}
