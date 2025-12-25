#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <dirent.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <linux/limits.h>

int main(int argc, char *argv[])
{
    DIR *dir;
    struct dirent *entry;
    struct stat st;
    char filePath[PATH_MAX];
    int count = 0;

    if (argc != 2)
    {
        printf("Usage: %s <directory_name>\n", argv[0]);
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
        /* Skip . and .. */
        if (strcmp(entry->d_name, ".") == 0 ||
            strcmp(entry->d_name, "..") == 0)
            continue;

        snprintf(filePath, sizeof(filePath),
                 "%s/%s", argv[1], entry->d_name);

        if (stat(filePath, &st) == -1)
            continue;

        /* Check regular file and size = 0 */
        if (S_ISREG(st.st_mode) && st.st_size == 0)
        {
            if (unlink(filePath) == 0)
            {
                printf("Deleted: %s\n", entry->d_name);
                count++;
            }
        }
    }

    closedir(dir);

    printf("Total empty files deleted: %d\n", count);
    return 0;
}
