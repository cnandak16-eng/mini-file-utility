#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include "fileutil.h"
int file_read(const char *source) {
    int fd;
    ssize_t n;
    char buf[4096];
    int fail = 0;
    fd = open(source, O_RDONLY);
    if (fd == -1) {
        perror("open");
        return 1;
    }
    while (1) {
        do
        {
            n = read(fd, buf, sizeof(buf));
        }while(n==-1 && errno==EINTR);
        if (n == 0) {
            break;
        }
        if (n == -1) {
            perror("read");
            fail = 1;
            break;
        }
        ssize_t x = 0;
        while (x < n) {
            ssize_t w;
            do
            {
                w = write(STDOUT_FILENO, buf + x, n - x);
            }while(w==-1 && errno==EINTR);
            if (w == -1) {
                perror("write");
                fail = 1;
                break;
            }
            if (w == 0) {
                fprintf(stderr, "write made no progress\n");
                fail = 1;
                break;
            }
            x += w;
        }
        if (fail) {
            break;
        }
    }
    if (close(fd) == -1) {
        perror("close");
        fail = 1;
    }
    return fail;
}
