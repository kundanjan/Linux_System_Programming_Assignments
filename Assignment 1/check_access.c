#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

int main(int argc, char *argv[])
{
    int mode;

    if (argc != 3)
    {
        printf("Usage: %s <file_name> <R/W/X>\n", argv[0]);
        return -1;
    }

    if (strcmp(argv[2], "R") == 0)
        mode = R_OK;
    else if (strcmp(argv[2], "W") == 0)
        mode = W_OK;
    else if (strcmp(argv[2], "X") == 0)
        mode = X_OK;
    else
    {
        printf("Invalid mode\n");
        return -1;
    }

    if (access(argv[1], mode) == 0)
        printf("Accessible\n");
    else
    {
        printf("Not accessible\n");
        perror("Reason");
    }

    return 0;
}
