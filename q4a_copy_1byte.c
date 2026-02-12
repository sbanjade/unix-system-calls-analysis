// q4a_copy_1byte.c
// Copy src -> dst one byte at a time using read()/write().
// Exit immediately on any error.

#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static void die(const char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <src> <dst>\n", argv[0]);
        return 1;
    }

    int in = open(argv[1], O_RDONLY);
    if (in < 0) die("open(src)");

    int out = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0600);
    if (out < 0) die("open(dst)");

    unsigned char b;

    while (1) {
        ssize_t r = read(in, &b, 1);
        if (r < 0) die("read");
        if (r == 0) break; // EOF

        ssize_t w = write(out, &b, 1);
        if (w < 0) die("write");
        if (w != 1) {
            fprintf(stderr, "short write\n");
            exit(1);
        }
    }

    if (close(in) != 0) die("close(src)");
    if (close(out) != 0) die("close(dst)");

    return 0;
}
