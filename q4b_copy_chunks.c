// q4b_copy_chunks.c
// Copies src -> dst using read()/write() with a buffer size given on the command line.
// Exits immediately on any error.

#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static void die(const char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char **argv) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <src> <dst> <chunk_bytes>\n", argv[0]);
        return 1;
    }

    long chunk = strtol(argv[3], NULL, 10);
    if (chunk <= 0 || chunk > 1024 * 1024) {
        fprintf(stderr, "Invalid chunk size: %ld\n", chunk);
        return 1;
    }

    int in = open(argv[1], O_RDONLY);
    if (in < 0) die("open(src)");

    int out = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0600);
    if (out < 0) die("open(dst)");

    unsigned char *buf = (unsigned char *)malloc((size_t)chunk);
    if (!buf) {
        fprintf(stderr, "malloc failed\n");
        return 1;
    }

    while (1) {
        ssize_t r = read(in, buf, (size_t)chunk);
        if (r < 0) die("read");
        if (r == 0) break;

        ssize_t off = 0;
        while (off < r) {
            ssize_t w = write(out, buf + off, (size_t)(r - off));
            if (w < 0) die("write");
            if (w == 0) {
                fprintf(stderr, "write returned 0 unexpectedly\n");
                exit(1);
            }
            off += w;
        }
    }

    free(buf);
    if (close(in) != 0) die("close(src)");
    if (close(out) != 0) die("close(dst)");
    return 0;
}
