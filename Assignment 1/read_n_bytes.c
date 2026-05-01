#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    int fd;
    int n;
    char *buffer;

    if (argc != 3)
    {
        printf("Usage: %s <file_name> <N>\n", argv[0]);
        return -1;
    }

    n = atoi(argv[2]);
    buffer = malloc(n);

    fd = open(argv[1], O_RDONLY);
    if (fd < 0)
    {
        perror("open");
        return -1;
    }

    int bytes = read(fd, buffer, n);
    if (bytes < 0)
    {
        perror("read");
        return -1;
    }

    write(STDOUT_FILENO, buffer, bytes);

    close(fd);
    free(buffer);
    return 0;
}
