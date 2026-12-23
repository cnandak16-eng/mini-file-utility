#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <inttypes.h>
#include "fileutil.h"
int file_size(const char *source)
{
    int fd, fail = 0;
    off_t n;
    fd = open(source, O_RDONLY);
    if (fd == -1)
    {
        perror("open");
        fail = 1;
        return 1;
    }
    n = lseek(fd, 0, SEEK_END);
    if (n == -1)
    {
        perror("lseek");
        fail = 1;
    }
    else
    {
        printf("file size: %jd bytes\n", (intmax_t)n);
    }
    if (close(fd) == -1)
    {
        perror("close");
        fail = 1;
        return 1;
    }
    return fail ? 1 : 0;
}