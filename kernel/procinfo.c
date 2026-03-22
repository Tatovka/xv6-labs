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

const char* procstate_to_str[] = {"UNUSED", "USED", "SLEEPING", "RUNNABLE", "RUNNING", "ZOMBIE"};

struct procinfo collect_info(struct proc* proc) {
    struct procinfo pi = (struct procinfo) {proc->pid, 0, {0}, {0}};
    strncpy(pi.procname, proc->name, 16);
    strncpy(pi.state, procstate_to_str[proc->state], 16);
    acquire(&wait_lock);
    if (proc->parent != 0) {
        acquire(&proc->parent->lock);
        pi.parentPid = proc->parent->pid;
        release(&proc->parent->lock);
    }
    release(&wait_lock);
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
            running++;
            if (running > lim) {
                release(&(proc[i].lock));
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
                release(&(proc[i].lock));
                return PI_ADDR_ERR;
            }
        }
        release(&(proc[i].lock));
    }
    return running;
}