#include <stdarg.h>

#include "types.h"
#include "param.h"
#include "spinlock.h"
#include "sleeplock.h"
#include "fs.h"
#include "file.h"
#include "memlayout.h"
#include "riscv.h"
#include "defs.h"
#include "proc.h"

int zeroread(int user_dst, uint64 dst, int n) {
    const int BUFSZ = 16;
    static char null[16] = {0};
    for (int i = 0; i < n / BUFSZ; ++i)
        if (either_copyout(user_dst, dst + i * BUFSZ, null, BUFSZ) < 0) return -1;
    uint64 lastBlock = dst + n / BUFSZ * BUFSZ;
    if (either_copyout(user_dst, lastBlock, null, n % BUFSZ) < 0) return -1;
    return n;
}

static int urandom_seed = 0x42424200;
static struct spinlock urandom_lock;

int next_random() {
    const int a = 1664525;
    const int c = 1013904223;
    acquire(&urandom_lock);
    urandom_seed = urandom_seed * c + a; 
    int res = urandom_seed;
    release(&urandom_lock);
    return res; 
}

int urandomread(int user_dst, uint64 dst, int n) {
    for (int i = 0; i < n / sizeof(int); ++i) {
        int rand = next_random();
        if (either_copyout(user_dst, dst + i * sizeof(int), (char*)&rand, sizeof(int)) < 0) 
            return -1;
    }
    int rand = next_random();
    uint64 lastBlock = dst + n / sizeof(int) * sizeof(int);
    if (either_copyout(user_dst, lastBlock, (char*) &rand, n % sizeof(int)) < 0) 
        return -1;
    return n;
}

int urandomwrite(int user_src, uint64 src, int n) {
    if (n != sizeof(urandom_seed)) return -1;
    acquire(&urandom_lock);
    int result = either_copyin((char*)&urandom_seed, user_src, src, sizeof(urandom_seed));
    release(&urandom_lock);
    if (result < 0) return -1;
    return sizeof(urandom_seed);
}

static uint64 nullstat_cnt = 0;
static struct spinlock nullstat_lock;

int nullstatread(int user_dst, uint64 dst, int n) {
    if (n != sizeof(uint64)) return -1;
    acquire(&nullstat_lock);
    int result = either_copyout(user_dst, dst, (char*) &nullstat_cnt, sizeof(uint64));
    release(&nullstat_lock); 
    if (result < 0) return -1;
    return sizeof(uint64);
}

int nullstatwrite(int n) {
    acquire(&nullstat_lock);
    nullstat_cnt += n;
    release(&nullstat_lock);
    return n;
}

int utilsread(int user_dst, uint64 dst, int n, int minor) {
    switch (minor) {
        case DEVNULL:
            return 0;
        case DEVZERO: {
            return zeroread(user_dst, dst, n);
        }
        case DEVURANDOM: {
            return urandomread(user_dst, dst, n);
        }
        case DEVNULLSTAT: {
            return nullstatread(user_dst, dst, n);
        }
        default:
            return -1;
    }
}

int utilswrite(int user_dst, uint64 src, int n, int minor) {
    switch (minor) {
        case DEVNULL:
            return n;
        case DEVZERO: {
            return -1;
        }
        case DEVURANDOM: {
            return urandomwrite(user_dst, src, n);
        }
        case DEVNULLSTAT: {
            return nullstatwrite(n);
        }
        default:
            return -1;
    }
}

void utilsinit() {
    devsw[SYMBOLIC] = (struct devsw) {
        read: utilsread, 
        write: utilswrite
    };
    initlock(&urandom_lock, "urandom");
    initlock(&nullstat_lock, "nullstat");
}