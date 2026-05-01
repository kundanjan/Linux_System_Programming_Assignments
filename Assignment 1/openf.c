#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
    int fd;

    if (argc != 2)
    {
        printf("Usage: %s <file_name>\n", argv[0]);
        return -1;
    }

    fd = open(argv[1], O_RDONLY);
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
