#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <dirent.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>
#include <stdlib.h>
#include <linux/limits.h>

#define BUF_SIZE 4096

int copy_file(const char *src, const char *dest)
{
    int fd_src, fd_dest;
    char buffer[BUF_SIZE];
    ssize_t bytes;

    fd_src = open(src, O_RDONLY);
    if (fd_src < 0)
        return -1;

    fd_dest = open(dest, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd_dest < 0)
    {
        close(fd_src);
        return -1;
    }

    while ((bytes = read(fd_src, buffer, BUF_SIZE)) > 0)
    {
        write(fd_dest, buffer, bytes);
    }

    close(fd_src);
    close(fd_dest);
    return 0;
}

int main(int argc, char *argv[])
{
    DIR *dir;
    struct dirent *entry;
    struct stat st;
    char srcPath[PATH_MAX];
    char destPath[PATH_MAX];
    int count = 0;

    if (argc != 3)
    {
        printf("Usage: %s <source_dir> <destination_dir>\n", argv[0]);
        return -1;
    }

    dir = opendir(argv[1]);
    if (dir == NULL)
    {
        perror("opendir");
        return -1;
    }

    while ((entry = readdir(dir)) != NULL)
    {
        if (strcmp(entry->d_name, ".") == 0 ||
            strcmp(entry->d_name, "..") == 0)
            continue;

        snprintf(srcPath, sizeof(srcPath), "%s/%s", argv[1], entry->d_name);
        snprintf(destPath, sizeof(destPath), "%s/%s", argv[2], entry->d_name);

        if (stat(srcPath, &st) == -1)
            continue;

        /* Move only regular files */
        if (S_ISREG(st.st_mode))
        {
            /* Try rename first */
            if (rename(srcPath, destPath) == 0)
            {
                count++;
            }
            else if (errno == EXDEV) /* Different filesystem */
            {
                if (copy_file(srcPath, destPath) == 0)
                {
                    unlink(srcPath);
                    count++;
                }
            }
        }
    }

    closedir(dir);

    printf("Total files moved: %d\n", count);
    return 0;
}
