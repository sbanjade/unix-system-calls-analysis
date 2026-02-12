// q3_fds.c
// Determines which file descriptors are pre-opened, and finds the first free fd.
// Uses dup(2) and open(2) as suggested. Also verifies open/closed using fcntl(2).
// Terminates on any unexpected error.

#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static void die(const char *msg) {
    perror(msg);
    exit(1);
}

// Returns 1 if fd is open, 0 if closed. Exits on unexpected errors.
static int fd_is_open(int fd) {
    errno = 0;
    int r = fcntl(fd, F_GETFD);
    if (r == -1) {
        if (errno == EBADF) return 0;   // not open
        die("fcntl(F_GETFD)");          // unexpected error
    }
    return 1;
}

int main(void) {
    printf("===Pre-opened file descriptors ===\n");

    // 1) Determine the first free fd using dup().
    // dup() returns the lowest-numbered available descriptor.
    errno = 0;
    int first_free_dup = dup(0);
    if (first_free_dup < 0) {
        // If stdin is not open, dup(0) can fail; that's an environment fact.
        // We must not guess, so we report and fall back to open().
        perror("dup(0) failed (stdin may be closed)");
    } else {
        printf("First free fd (via dup(0)) = %d\n", first_free_dup);
        if (close(first_free_dup) != 0) die("close(first_free_dup)");
    }

    // 2) Determine the first free fd using open() as a cross-check.
    // open() also returns the lowest free fd.
    errno = 0;
    int fd = open("/dev/null", O_RDONLY);
    if (fd < 0) die("open(/dev/null)");
    printf("First free fd (via open(/dev/null)) = %d\n", fd);
    if (close(fd) != 0) die("close(/dev/null fd)");

    // 3) Print which fds are open in a range.
    // 0..31 is usually enough to show "pre-opened" ones.
    // If you want, increase this to 0..127.
    int maxfd = 31;

    printf("\nOpen FDs in range 0..%d at program runtime:\n", maxfd);
    for (int i = 0; i <= maxfd; i++) {
        if (fd_is_open(i)) {
            printf("  fd %d is OPEN\n", i);
        }
    }

    // 4) Explicitly show the first free descriptor number by probing with dup().
    // We do a "probe dup" from any guaranteed open fd: try 0, else 1, else 2.
    int base = -1;
    if (fd_is_open(0)) base = 0;
    else if (fd_is_open(1)) base = 1;
    else if (fd_is_open(2)) base = 2;

    if (base != -1) {
        int probe = dup(base);
        if (probe < 0) die("dup(base) probe");
        printf("\nProbe: dup(%d) returned %d, so %d was free.\n", base, probe, probe);
        if (close(probe) != 0) die("close(probe)");
    } else {
        printf("\nWarning: fds 0,1,2 all appear closed in this environment.\n");
    }

    printf("\nConclusion: the 'first free fd' is the number printed above.\n");
    return 0;
}
