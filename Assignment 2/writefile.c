#include <stdio.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
    int iRet = 0;     /* Return value of write() */
    int fd = 0;       /* File Descriptor */

    if (argc != 3)
    {
        printf("Usage: %s <file_name> <string_to_append>\n", argv[0]);
        return -1;
    }

    fd = open(argv[1], O_WRONLY | O_APPEND);
    if (fd == -1)
    {
        printf("Unable to open the file : %s\n", strerror(errno));
        return -1;
    }

    iRet = write(fd, argv[2], strlen(argv[2]));
    if (iRet == -1)
    {
        printf("Unable to write into file : %s\n", strerror(errno));
        close(fd);
        return -1;
    }

    printf("File updated successfully, %d bytes appended!!\n", iRet);

    close(fd);
    return 0;
}
