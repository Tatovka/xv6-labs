#include "types.h"
#include "param.h"
#include "riscv.h"
#include "defs.h"
#include "spinlock.h"
#include "sleeplock.h"
#include "syscall.h"
#include "fs.h"
#include "file.h"

struct mutex {
    struct sleeplock sl;
};

int releasemutex(struct mutex* mut) {
    if (!holdingsleep(&mut->sl)) return -1;
    releasesleep(&mut->sl);
    return 0;
}

int acquiremutex(struct mutex* mut) {
    if (holdingsleep(&mut->sl)) return -1;
    acquiresleep(&mut->sl);
    return 0;
}

int mutex_holder(struct mutex* mut) {
    return mut->sl.pid;
}

int mutexalloc(struct file** m) {
    if ((*m = filealloc()) == 0) return -1;
    struct file* fp = *m;
    fp->type = FD_MUTEX;
    struct mutex* mut;
    if((mut = (struct mutex*)kalloc()) == 0) {
        fileclose(*m);
        return -1;
    }
    initsleeplock(&mut->sl, "mutex");
    fp->mutex = mut;
    fp->readable = 0;
    fp->writable = 0;
    printf("mutex %lx created\n", (uint64)mut);
    return 0;
}

int mutexclose(struct file* f) {
    struct mutex* mut = f->mutex;
    kfree(mut);
    printf("mutex %lx closed\n", (uint64)f->mutex);
    return 0;
}