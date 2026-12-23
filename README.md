# Mini File Utility

A command-line file utility written in C using Linux system calls. The
program provides basic operations for reading, copying, appending to,
measuring, and extracting data from files.

## Features

-   **Read**: Print the contents of a file to standard output.
-   **Copy**: Copy the contents of one file into another.
-   **Append**: Append a string to the end of a file.
-   **Size**: Display the size of a file in bytes.
-   **Extract**: Print a specified number of bytes from a file, starting
    at a given offset.

## Project Structure

``` text
files-proj/
├── src/
│   ├── main.c
│   ├── read.c
│   ├── copy.c
│   ├── append.c
│   ├── size.c
│   └── extract.c
├── include/
│   └── fileutil.h
├── Makefile
└── README.md
```

## Requirements

-   Linux or a Linux-compatible environment (for example, WSL with
    Ubuntu)
-   GCC
-   GNU Make

## Build

From the project root directory, run:

``` bash
make
```

This builds the executable named `a`.

To remove the executable:

``` bash
make clean
```

## Usage

Run commands from the project root directory:

``` text
./a <operation> <arguments>
```

### 1. Read a file

Prints the contents of the specified file:

``` bash
./a read ./src/sample.txt
```

### 2. Copy a file

Copies the source file into the destination file. The destination is
created if it does not exist; if it already exists, its previous
contents are overwritten.

``` bash
./a copy ./src/sample.txt dest.txt
```

### 3. Append text to a file

Appends the supplied text to the end of the specified file. The file is
created if it does not exist.

``` bash
./a append dest.txt " good morning"
```

### 4. Display file size

Displays the size of the specified file in bytes:

``` bash
./a size dest.txt
```

### 5. Extract bytes from a file

Prints a specified number of bytes, starting at the given zero-based
offset:

``` bash
./a extract dest.txt 10 12
```

In this example, the program prints up to 12 bytes beginning at offset
10. If the requested range extends beyond the end of the file, the
available bytes are printed.

## Linux System Calls and Concepts

The project uses or practices the following Linux/POSIX interfaces and
concepts:

-   `open()` --- open or create a file.
-   `read()` --- read data from a file descriptor.
-   `write()` --- write data to a file descriptor or standard output.
-   `close()` --- close an open file descriptor.
-   `lseek()` --- change a file offset; used to determine file size and
    seek to an extraction offset.
-   File status flags such as `O_RDONLY`, `O_WRONLY`, `O_CREAT`,
    `O_TRUNC`, and `O_APPEND`.
-   File descriptors and standard input/output.
-   Buffer-based I/O, including handling files larger than the buffer.
-   Partial writes and return-value/error checking.
-   Command-line arguments (`argc` and `argv`).
-   Parsing numeric arguments with `strtol()` for the extract operation.
-   Modular C programming using a shared header file.

## Notes

-   File paths are resolved relative to the current working directory,
    not relative to the executable's location.
-   The read and extract operations write file bytes as-is; they do not
    automatically add a newline.
-   The `Makefile` currently uses a simple build rule that compiles all
    source files into one executable.
