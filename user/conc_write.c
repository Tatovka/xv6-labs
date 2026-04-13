#include "kernel/types.h"
#include "kernel/param.h"
#include "kernel/riscv.h"
#include "kernel/spinlock.h"
#include "kernel/syscall.h"
#include "kernel/proc.h"
#include "kernel/procinfo.h"
#include "user/user.h"

int main(int argc, char** argv) {
    int mutfd;
    int sync = (argc > 0 && strcmp(argv[1], "-s") == 0);
    if (sync == 1) {
        mutfd = mutex();
        if (mutfd < 0) {
            fprintf(2, "failed to create mutex");
            return 1;
        }
    }
    int pid = fork();
    if (pid > 0) {
        pid = fork();
        if (pid > 0) {
            wait(0);
            return 0;
        } 
    }
    if (pid == -1) {
        fprintf(2, "failed to fork");
        wait(0);
        return 1;
    }
    pid = getpid();
    for (int i = 0; i < argc; ++i) {
        char* s = argv[i];
        while (*s != 0){
            if (sync && mutex_lock(mutfd) < 0) {
                fprintf(2, "failed to lock mutex");
                return 1;
            }
            printf("%d: arg %d, char %c\n", pid, i, *s);
            if (sync && mutex_unlock(mutfd) < 0) {
                fprintf(2, "failed to unlock mutex");
                return 1;
            }
            ++s;
        }
    }
    return 0;
}