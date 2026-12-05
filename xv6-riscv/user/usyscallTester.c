#include "kernel/types.h"
#include "kernel/riscv.h"
#include "kernel/memlayout.h"
#include "user/user.h"

struct usyscall *pidChecker = (struct usyscall *)USYSCALL;

int main(int argc, char *argv[]) {
    int pid, start, end;
    printf("checking for correctness\nusys: %d, getpid: %d\n", pidChecker->pid, getpid());

    start = uptime();
    for(int i = 0; i < 99999; i++) {
        pid = pidChecker->pid;
    }
    end = uptime();
    printf("usys pid: %d, time: %d\n", pid, (end - start));

    start = uptime();
    for(int i = 0; i < 99999; i++) {
        pid = getpid();
    }
    end = uptime();
    printf("pid from kernel: %d, time: %d\n", pid, (end - start));

    pid = fork();
    if (pid < 0) {
      printf("fork failed\n");
      exit(1);
    }
    if (pid == 0) {
        printf("fork test child usys: %d getpid: %d\n", pidChecker->pid, getpid());
        exit(0);
    } else {
        wait(0);
    }
    printf("parents pid again: %d\n", pidChecker->pid);
    return 0;
}