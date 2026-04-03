#include "kernel/types.h"
#include "kernel/param.h"
#include "kernel/riscv.h"
#include "kernel/spinlock.h"
#include "kernel/syscall.h"
#include "kernel/proc.h"
#include "kernel/procinfo.h"
#include "user/user.h"
#include "kernel/mutex.h"
#include "kernel/fcntl.h"


#define assert(b, msg) do { \
        if (!(b)) {\
            fprintf(2, msg);\
            exit(1); \
        }\
    } while(0);
    
int main(int argc, char** argv) {
    int fd = open("urandom", O_RDWR);
    int buf;
    int res = read(fd, &buf, 4);
    printf("%d\n", buf);
    return 0;
}