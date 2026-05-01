#include <stdio.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
    int iRet = 0;          /* Return value of read() */
    int fd = 0;            /* File Descriptor */
    char Buffer[50];       /* Buffer */
    int byteCount = 0;     /* Total bytes read */

    if (argc != 2)
    {
        printf("Usage: %s <file_name>\n", argv[0]);
        return -1;
    }

    memset(Buffer, '\0', sizeof(Buffer));

    fd = open(argv[1], O_RDONLY);
    if (fd == -1)
    {
        printf("Unable to open the file : %s\n", strerror(errno));
        return -1;
    }

    while ((iRet = read(fd, Buffer, sizeof(Buffer))) > 0)
    {
        write(STDOUT_FILENO, Buffer, iRet);
        byteCount += iRet;
        memset(Buffer, '\0', sizeof(Buffer));
    }

    if (iRet == -1)
    {
        perror("read");
    }

    printf("\n\nTotal number of bytes read : %d\n", byteCount);

    close(fd);
    return 0;
}
