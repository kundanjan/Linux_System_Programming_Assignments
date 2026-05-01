#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>
#include <time.h>

int main(int argc, char *argv[])
{
    struct stat st;

    if (argc != 2)
    {
        printf("Usage: %s <file_name>\n", argv[0]);
        return -1;
    }

    if (stat(argv[1], &st) < 0)
    {
        perror("stat");
        return -1;
    }

    printf("Inode: %ld\n", st.st_ino);
    printf("Size: %ld bytes\n", st.st_size);
    printf("Hard Links: %ld\n", st.st_nlink);
    printf("UID: %d\n", st.st_uid);
    printf("GID: %d\n", st.st_gid);

    printf("Permissions: %o\n", st.st_mode & 0777);

    printf("Last Access: %s", ctime(&st.st_atime));
    printf("Last Modify: %s", ctime(&st.st_mtime));

    printf("File Type: ");
    if (S_ISREG(st.st_mode)) printf("Regular File\n");
    else if (S_ISDIR(st.st_mode)) printf("Directory\n");
    else printf("Other\n");

    return 0;
}
