#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <errno.h>
#include "fileutil.h"
int file_copy(const char *source, const char *destination)
{
    int fds, fdd, fail = 0;
    ssize_t n;
    char buf[4096];
    struct stat src_stat,dest_stat;
    fds = open(source, O_RDONLY);
    if (fds == -1)
    {
        perror("open source");
        return 1;
    }
    fdd = open(destination, O_CREAT | O_WRONLY , 0644);
    if (fdd == -1)
    {
        perror("open destination");
        close(fds);
        return 1;
    }
    if(fstat(fds,&src_stat)==-1 || fstat(fdd,&dest_stat)==-1)
    {
        perror("fstat");
        close(fds);
        close(fdd);
        return 1;
    }
    if(src_stat.st_dev==dest_stat.st_dev && src_stat.st_ino==dest_stat.st_ino)
    {
        fprintf(stderr,"error: source and destination are same file\n");
        close(fds);
        close(fdd);
        return 1;
    }
    if(ftruncate(fdd,0)==-1)
    {
        perror("ftruncate");
        close(fds);
        close(fdd);
        return 1;
    }
    while (1)
    {
        do
        {
            n = read(fds, buf, sizeof(buf));
        }while(n==-1 && errno==EINTR);
        if (n == -1)
        {
            perror("unsucessful read\n");
            fail = 1;
            break;
        }
        if (n == 0)
        {
            break;
        }
        ssize_t x = 0;
        while (x < n)
        {
            ssize_t w;
            do
            {
                w = write(fdd, buf + x, n - x);
            }while(n==-1 && errno==EINTR);
            if (w == 0)
            {
                fail = 1;
                break;
            }
            if (w == -1)
            {
                perror("write");
                fail = 1;
                break;
            }
            x += w;
        }
        if (fail)
            break;
    }
    if (close(fds) == -1) {
        perror("close source");
        fail = 1;
    }
    if (close(fdd) == -1) {
        perror("close destination");
        fail = 1;
    }
    if (fail)
    {
        return 1;
    }
    return 0;
}