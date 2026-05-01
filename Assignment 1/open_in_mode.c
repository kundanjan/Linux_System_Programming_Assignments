#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

int main(int argc, char *argv[])
{
    int fd, flags = 0;

    if (argc != 3)
    {
        printf("Usage: %s <file_name> <mode>\n", argv[0]);
        return -1;
    }

    if (strcmp(argv[2], "R") == 0)
        flags = O_RDONLY;
    else if (strcmp(argv[2], "W") == 0)
        flags = O_WRONLY | O_CREAT;
    else if (strcmp(argv[2], "RW") == 0)
        flags = O_RDWR | O_CREAT;
    else if (strcmp(argv[2], "A") == 0)
        flags = O_WRONLY | O_APPEND | O_CREAT;
    else
    {
        printf("Invalid mode\n");
        return -1;
    }

    fd = open(argv[1], flags, 0644);
    if (fd < 0)
    {
        perror("open");
        return -1;
    }

    printf("File opened successfully\n");
    printf("File Descriptor: %d\n", fd);

    close(fd);
    return 0;
}
