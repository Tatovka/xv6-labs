#include "kernel/procinfo.h"
#include "kernel/types.h"
#include "user/user.h"
#define assert(b, msg) do { \
        if (!(b)) {\
            fprintf(2, msg);\
            exit(1); \
        }\
    } while(0);

int main() {
    struct procinfo* procs = malloc(64 * sizeof(struct procinfo));

    printf("case 1 - get proc cnt: ");
    int resNull = ps_listinfo(0, 0);
    printf("running %d\n", resNull);

    printf("case 2 - small buffer\n");
    int resSmallBuf = ps_listinfo(procs, 0);
    assert(resSmallBuf > 0, "resSmallBuf > 0");

    printf("case 3 - incorrect addr\n");
    int resIncAddr = ps_listinfo((struct procinfo*) 1, 64);
    assert(resIncAddr == PI_ADDR_ERR, "resIncAddr == PI_ADDR_ERR");

    printf("case 4 - correct\n");
    int resOK = ps_listinfo(procs, 64);
    assert(resOK < 64, "resOK < 64");
    for (int i = 0; i < resOK; ++i) {
        printf("%d %s %s", procs[i].pid, procs[i].name, procstate_to_str[procs[i].state]);
        if  (procs[i].parentPid != 0) {
            printf("; ppid: %d\n", procs[i].parentPid);
        }
        else printf("\n");
    }

    printf("case 5 - new proc \n");
    int procs_cnt = ps_listinfo(0, 0);
    int child = fork();
    if (child == 0) {
        pause(1);
        exit(0);
    }
    int resNew = ps_listinfo(procs, procs_cnt);
    assert(resNew > procs_cnt, "res > procs_cnt");
    printf("passed\n");
    wait(0);
    return 0;
}