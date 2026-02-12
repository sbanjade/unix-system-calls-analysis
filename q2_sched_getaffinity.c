//Name: Sachin Banjade
//EUID: SB3064

#define _GNU_SOURCE
#include <errno.h>
#include <sched.h>
#include <stdio.h>
#include <unistd.h>

int
main(void)
{
    long ncores = sysconf(_SC_NPROCESSORS_ONLN);
    if (ncores < 1) {
        perror("sysconf(_SC_NPROCESSORS_ONLN)");
        return 1;
    }

    cpu_set_t mask;
    CPU_ZERO(&mask);

    if (sched_getaffinity(0, sizeof(mask), &mask) != 0) {
        perror("sched_getaffinity");
        return 1;
    }

    printf("%ld cores found\n", ncores);
    printf("CPU affinity mask (0 = not allowed, 1 = allowed):\n");

    for (long i = 0; i < ncores; i++) {
        printf("%d", CPU_ISSET((int)i, &mask) ? 1 : 0);
        if (i != ncores - 1)
            printf(" ");
    }
    printf("\n");

    return 0;
}
