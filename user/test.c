#include "kernel/types.h"
#include "kernel/param.h"
#include "kernel/riscv.h"
#include "kernel/spinlock.h"
#include "kernel/syscall.h"
#include "kernel/proc.h"
#include "kernel/procinfo.h"
#include "user/user.h"
#include "kernel/mutex.h"

#define assert(b, msg) do { \
        if (!(b)) {\
            fprintf(2, msg);\
            exit(1); \
        }\
    } while(0);
    
int syncMut;
int exitMut1;
int exitMut2;
int mutOtherUnlock;
int mutClose;


struct mutex_info get_info(int fd) {
    struct mutex_info info;
    assert(mutex_info(fd, (uint64)&info) >= 0, "failed to get mutex info");
    return info;
};

void try_mutex(int* mut) {
    if ((*mut = mutex()) < 0) {
        fprintf(2, "failed to create mutex");
        exit(1);
    }
}

void proc1() {
    struct mutex_info info = get_info(syncMut);
    assert(info.refs == 2, "fail: mutex was not duplicated");
    //2(б). закрытие мьютекса захваченного другим процессом
    close(exitMut2);
    assert(mutex_lock(syncMut) >= 0, "failed to lock on syncMut");
    assert(mutex_lock(mutOtherUnlock) >= 0, "failed to lock");
    //2(а). закрытие мьютекса захваченного текущим процессом
    close(syncMut);
    mutex_lock(exitMut1);
    //3. завершение с захваченным мьютексом
    exit(0);
}

void proc2() {
    //4. попытка разблокировать мьютекс, захваченный другим потоком
    assert(mutex_unlock(mutOtherUnlock) < 0, "fail: other process unlocked mutex");
    mutex_lock(exitMut2);
    //3. завершение с захваченным мьютексом + мьютекс exitMut1 захвачен родительсим процессом
    exit(0);
}

void test1() {
    assert(mutex_lock(exitMut1) >= 0, "failed to lock");
    assert(mutex_lock(exitMut2) >= 0, "failed to lock");
    int childPid;
    if ((childPid = fork()) > 0) {
        printf("wait for child to close syncMut\n");
        while(1) { 
            struct mutex_info info = get_info(syncMut);
            //2(а). проверка close, при захваченном мьютексе
            if (info.refs < 2) {
                assert(info.holder == 0, "fail: mutex was not unlocked after close");
                info = get_info(mutOtherUnlock);
                assert(info.holder == childPid, "fail: wrong mutex holder");
                break;
            }
        }

        //2(б). проверка, что закрытие exitMut2 из proc1 не повлияла на мьютекс
        struct mutex_info info = get_info(exitMut2);
        assert(info.holder == getpid(), "fail: wrong mutex holder");

        printf("create second child\n");
        if (fork() > 0) {
            mutex_unlock(exitMut2);
            wait(0);

            //4. проверка, что попытка освободить mutOtherUnlock из proc2 не повлияла на мьютекс
            struct mutex_info info = get_info(mutOtherUnlock);
            assert(info.holder == childPid, "fail: wrong mutex holder");

            //3. проверка, что proc2 при завершении не повлиял на exitMut1
            info = get_info(exitMut1);
            assert(info.holder == getpid(), "fail: wrong mutex holder");

            mutex_unlock(exitMut1);
            wait(0);

            //3. проверка, что mutOtherUnlock освободился при завершении proc1
            info = get_info(mutOtherUnlock);
            assert(info.holder == 0, "fail: mutex was not unlocked");
            assert(info.refs == 1, "fail: wrong ref count");
            return;
        }
        proc2();
    }
    proc1();
}




int main(int argc, char** argv) {
    
    try_mutex(&syncMut);
    try_mutex(&mutOtherUnlock);
    try_mutex(&mutClose);
    try_mutex(&exitMut1);
    try_mutex(&exitMut2);

    //1. проверка read/write
    assert(write(syncMut, "aboba", 5) < 0, "fail: write to mutex");
    char buf;
    assert(read(syncMut, &buf, 1) < 0, "fail: read from mutex");

    test1();
    printf("exit parent\n");
    //после завершения должно вывестись 5 mutex closed
    return 0;
}