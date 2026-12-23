#ifndef FILEUTIL_H
#define FILEUTIL_H
int file_read(const char *source);

int file_copy(const char *source, const char *destination);

int file_append(const char *source, const char *text);

int file_size(const char *source);

int file_extract(const char *source, const char *offset_f,const char *bytes_f);

#endif