#include "kernel/procinfo.h"
#include "kernel/types.h"
#include "user/user.h"
int main() {
    int procs_cnt = ps_listinfo(0, 0);
    struct procinfo* procs;
    int res;
    while (1) {
        procs = malloc(procs_cnt * sizeof(struct procinfo));
        res = ps_listinfo(procs, procs_cnt);
        if (res < 0) {
            fprintf(2, "memory error");
            return 1;
        }
        if (res <= procs_cnt) break;
        procs_cnt *= 2;
        free(procs);
    }

    for (int i = 0; i < res; ++i) {
        printf("%d %s %s", procs[i].pid, procs[i].name, procstate_to_str[procs[i].state]);
        if  (procs[i].parentPid != 0) {
            printf("\t parent: %d %s", procs[i].parentPid, procs[i].pname);
        }
        printf("\n");
    }
    return 0;
}