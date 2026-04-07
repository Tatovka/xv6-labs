#include "types.h"
#include "param.h"
#include "riscv.h"
#include "defs.h"
#include "spinlock.h"
#include "syscall.h"
#include "kernel/proc.h"
#include "kernel/procinfo.h"

extern struct proc proc[NPROC];
extern struct spinlock wait_lock;

struct procinfo collect_info(struct proc* proc) {
    struct procinfo pi = (struct procinfo) {proc->pid, 0, {0}, {0}, 0};
    acquire(&wait_lock);
    if (proc->parent != 0) {
        acquire(&proc->parent->lock);
        pi.parentPid = proc->parent->pid;
        strncpy(pi.pname, proc->parent->name, PROC_NAME_MAX_SZ);
        release(&proc->parent->lock);
    }
    release(&wait_lock);

    acquire(&(proc->lock));
    strncpy(pi.name, proc->name, PROC_NAME_MAX_SZ);
    pi.state = proc->state - 1;
    release(&(proc->lock));
    return pi;   
}

uint64 sys_ps_listinfo (void) {
    struct proc* myp = myproc(); 
    struct procinfo* plist; 
    int lim;
    plist = (struct procinfo*) myp->trapframe->a0;
    argint(1, &lim);
    int running = 0;

    if (plist == 0) {
        for (int i = 0; i < NPROC; ++i) {
            acquire(&(proc[i].lock));
            if (proc[i].state != UNUSED) { 
                running++;
            }
            release(&(proc[i].lock));
        }
        return running;
    }

    for (int i = 0; i < NPROC; ++i) {
        acquire(&(proc[i].lock));
        if (proc[i].state != UNUSED) { 
            release(&(proc[i].lock));
            running++;
            if (running > lim) {
                return running;
            }
            struct procinfo info = collect_info(&proc[i]);
            int copyRes = copyout(
                myp->pagetable, 
                (uint64) (plist + running - 1), 
                (char*) &info, 
                sizeof(struct procinfo)
            );
            if (copyRes == -1) {
                return PI_ADDR_ERR;
            }
            continue;
        }
        release(&(proc[i].lock));
    }
    return running;
}