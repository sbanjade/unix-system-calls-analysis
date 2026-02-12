//Name: Sachin Banjade
//EUID: SB3064
// q2_fork.c
// Demonstrates fork() by creating a child, printing PIDs, and waiting for it.
// Exits on any error.

#include <errno.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void) {
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        // child
        printf("CHILD : pid=%ld ppid=%ld\n", (long)getpid(), (long)getppid());
        _exit(0);
    }

    // parent
    printf("PARENT: pid=%ld child_pid=%ld\n", (long)getpid(), (long)pid);

    int status = 0;
    pid_t w = waitpid(pid, &status, 0);
    if (w < 0) {
        perror("waitpid");
        return 1;
    }

    if (WIFEXITED(status)) {
        printf("PARENT: child exited with status %d\n", WEXITSTATUS(status));
    } else if (WIFSIGNALED(status)) {
        printf("PARENT: child killed by signal %d\n", WTERMSIG(status));
    } else {
        printf("PARENT: child ended abnormally (status=0x%x)\n", status);
    }

    return 0;
}
