#define PI_ADDR_ERR -1

enum procinfo_state { PIUSED, PISLEEPING, PIRUNNABLE, PIRUNNING, PIZOMBIE };

struct procinfo {
    int pid;
    int parentPid;
    char procname [16];
    char state [16]; 
};
int ps_listinfo (struct procinfo *plist, int lim); 