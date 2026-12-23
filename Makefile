a: src/read.c src/copy.c src/append.c src/extract.c src/size.c src/main.c include/fileutil.h
	gcc -Wall -Wextra -Iinclude src/main.c src/read.c src/copy.c src/append.c src/extract.c src/size.c  -o a
clean:
	rm -f a
.PHONY: clean