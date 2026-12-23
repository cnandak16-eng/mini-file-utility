#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include "fileutil.h"
int file_copy(const char *source, const char *destination)
{
    int fds, fdd, fail = 0;
    ssize_t n;
    char buf[4096];
    fds = open(source, O_RDONLY);
    if (fds == -1)
    {
        perror("open source");
        return 1;
    }
    fdd = open(destination, O_CREAT | O_WRONLY | O_TRUNC, 0644);
    if (fdd == -1)
    {
        perror("open destination");
        close(fds);
        return 1;
    }
    while (1)
    {
        n = read(fds, buf, sizeof(buf));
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
            ssize_t w = write(fdd, buf + x, n - x);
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