#define PI_ADDR_ERR -1
#define PROC_NAME_MAX_SZ 16

enum procinfo_state { PIUSED, PISLEEPING, PIRUNNABLE, PIRUNNING, PIZOMBIE };
const char* procstate_to_str[] = {"USED", "SLEEPING", "RUNNABLE", "RUNNING", "ZOMBIE"};

struct procinfo {
    int pid;
    int parentPid;
    char pname [PROC_NAME_MAX_SZ];
    char name [PROC_NAME_MAX_SZ];
    enum procinfo_state state; 
};

int ps_listinfo (struct procinfo *plist, int lim); 