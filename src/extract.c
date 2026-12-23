#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
int file_extract(const char *source, const char *offset_f, const char *bytes_f)
{
    int fd, fail = 0;
    char buf[4096];
    off_t n;
    fd = open(source, O_RDONLY);
    if (fd == -1)
    {
        perror("open");
        fail = 1;
        return 1;
    }
    char *end;
    errno = 0;
    long offset = strtol(offset_f, &end, 10);
    if (end == offset_f || *end != '\0' || offset < 0 || errno == ERANGE)
    {
        fail = 1;
        close(fd);
        return 1;
    }
    errno = 0;
    long bytes = strtol(bytes_f, &end, 10);
    if (end == bytes_f || *end != '\0' || bytes < 0 || errno == ERANGE)
    {
        close(fd);
        fail = 1;
        return 1;
    }
    n = lseek(fd, offset, SEEK_SET);
    if (n == -1)
    {
        perror("lseek");
        fail = 1;
        close(fd);
        return 1;
    }
    ssize_t rem = bytes;
    while (rem > 0)
    {
        size_t chunk;
        if (rem < (ssize_t)sizeof(buf))
            chunk = (size_t)rem;
        else
            chunk = sizeof(buf);
        ssize_t r;
        do
        {
            r = read(fd, buf, chunk);
        }while(r==-1 && errno==EINTR);
        if (r == 0)
        {
            break;
        }
        if (r == -1)
        {
            perror("read");
            fail = 1;
            break;
        }
        ssize_t total_write = 0;
        while (total_write < r)
        {
            ssize_t w;
            do
            {
                w = write(1, buf + total_write, r - total_write);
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
            total_write += w;
        }
        if (fail)
            break;
        rem -= r;
    }
    if (close(fd) == -1)
    {
        perror("close");
        fail = 1;
        return 1;
    }
    return fail;
}