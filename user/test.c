#include "kernel/types.h"
#include "kernel/param.h"
#include "kernel/riscv.h"
#include "kernel/spinlock.h"
#include "kernel/syscall.h"
#include "kernel/proc.h"
#include "kernel/procinfo.h"
#include "user/user.h"

#define assert(b, msg) do { \
        if (!(b)) {\
            fprintf(2, msg);\
            exit(1); \
        }\
    } while(0);

int main() {
    return 0;
}