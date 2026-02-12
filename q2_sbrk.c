//Name: Sachin Banjade
//EUID: SB3064
// q2_sbrk.c
// Demonstrates sbrk() by growing the heap, touching the new memory,
// and then shrinking it back. Exits on any error.

#define _GNU_SOURCE
#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <unistd.h>

int main(void) {
    errno = 0;
    void *before = sbrk(0);
    if (before == (void *)-1) {
        perror("sbrk(0) before");
        return 1;
    }

    const intptr_t inc = 4096; // typical page size
    errno = 0;
    void *oldbreak = sbrk(inc);
    if (oldbreak == (void *)-1) {
        perror("sbrk(+4096)");
        return 1;
    }

    errno = 0;
    void *after = sbrk(0);
    if (after == (void *)-1) {
        perror("sbrk(0) after");
        return 1;
    }

    printf("Program break before: %p\n", before);
    printf("sbrk returned old break: %p\n", oldbreak);
    printf("Program break after : %p\n", after);

    // Touch the newly allocated heap region [oldbreak, oldbreak+inc)
    unsigned char *p = (unsigned char *)oldbreak;
    p[0] = 0xAA;
    p[inc - 1] = 0x55;
    printf("Touched new heap bytes: first=0x%02X last=0x%02X\n", p[0], p[inc - 1]);

    // Shrink back to original size
    errno = 0;
    void *shrink = sbrk(-inc);
    if (shrink == (void *)-1) {
        perror("sbrk(-4096)");
        return 1;
    }

    errno = 0;
    void *final = sbrk(0);
    if (final == (void *)-1) {
        perror("sbrk(0) final");
        return 1;
    }
    printf("Program break final : %p\n", final);

    return 0;
}
