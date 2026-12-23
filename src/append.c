#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include "fileutil.h"
int file_append(const char *source, const char *text)
{
    int fd, fail = 0;
    fd = open(source, O_APPEND | O_CREAT | O_WRONLY, 0644);
    if (fd == -1)
    {
        perror("open");
        fail = 1;
        return 1;
    }
    ssize_t x = 0;
    ssize_t len = strlen(text);
    while (x < len)
    {
        ssize_t w;
        do
        {
            w = write(fd, text + x, len - x);
        }while(w==-1 && errno==EINTR);
        if (w == 0)
        {
            fprintf(stderr, "write made no progress\n");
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
    if (close(fd) == -1)
    {
        perror("close");
        fail = 1;
    }
    return fail ? 1 : 0;
}
