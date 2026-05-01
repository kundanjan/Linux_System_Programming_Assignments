#include<stdio.h>
#include<fcntl.h>
#include<unistd.h>
#include<string.h>
#include<errno.h>


int main(int argc,char* argv[]){

    int fd_src = 0;
    int fd_dest = 0;
    char Buffer;
    int iRet = 0;

    fd_src  = open(argv[1],O_RDONLY);
    fd_dest = open(argv[2], O_WRONLY| O_CREAT | O_TRUNC,0777);

    if(fd_dest == -1 || fd_src == -1){
        printf("Error :  %s\n",strerror(errno));
        return -1;
    }

    while (read(fd_src,&Buffer,sizeof(Buffer)))
    {
        // printf("%s\n",Buffer);
        iRet = write(fd_dest,&Buffer,sizeof(Buffer));
        if(iRet == -1){
            printf("%s\n",strerror(errno));
        }
        memset(&Buffer,'\0',sizeof(Buffer));
    }

    printf("Success!\n");
    close(fd_dest);
    close(fd_src);    

    return 0;
}