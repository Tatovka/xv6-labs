#include "types.h"
#include "param.h"
#include "riscv.h"
#include "defs.h"
#include "spinlock.h"
#include "sleeplock.h"
#include "syscall.h"
#include "fs.h"
#include "file.h"
#include "proc.h"
#include "mutex.h"

int mutexalloc(struct file** m);
int releasemutex(struct mutex* mut);
int acquiremutex(struct mutex* mut);
int fdalloc(struct file *f);

uint64 sys_mutex(void) {
    struct file* f;
    struct proc* myp = myproc();
    if (mutexalloc(&f) < 0) {
        return -1;
    }
    int fd = fdalloc(f);
    if (fd < 0) {
        fileclose(f);
        return -1;
    }
    myp->ofile[fd] = f;
    return fd;
}

uint64 sys_mutex_lock(void) {
    int fd;
    argint(0, &fd);
    struct proc* myp = myproc(); 
    acquire(&myp->lock);
    if (myp->ofile[fd]->type != FD_MUTEX) {
        release(&myp->lock);
        return -1;
    }
    struct mutex* mut = myp->ofile[fd]->mutex;  
    release(&myp->lock);
    return acquiremutex(mut);
}

uint64 sys_mutex_unlock(void) {
    int fd;
    argint(0, &fd);
    struct proc* myp = myproc(); 
    acquire(&myp->lock);
    if (myp->ofile[fd]->type != FD_MUTEX) {
        release(&myp->lock);
        return -1;
    }
    struct mutex* mut = myp->ofile[fd]->mutex;
    release(&myp->lock);
    return releasemutex(mut);
}

int mutex_holder(struct mutex* mut);
uint64 sys_mutex_info() {
    int fd;
    uint64 buf;
    argint(0, &fd);
    struct proc* myp = myproc(); 
    buf = myp->trapframe->a1;
    acquire(&myp->lock);
    if (myp->ofile[fd]->type != FD_MUTEX) {
        release(&myp->lock);
        return -1;
    }
    struct mutex_info res = {myp->ofile[fd]->ref, mutex_holder(myp->ofile[fd]->mutex)};
    int copyRes = copyout(
                myp->pagetable, 
                buf, 
                (char*) &res, 
                sizeof(struct mutex_info)
            );
    release(&myp->lock);
    return copyRes;
}