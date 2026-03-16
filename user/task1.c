#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
void child_code() {
    pause(100);
}

void parent_code(int argc, char** argv, int pid) {
    printf("started ps with pid = %d \n", pid);
    if (argc > 1 && strcmp(argv[1], "-k") == 0) {
        printf("killing the child\n");
        kill(pid);
    }
    int status;
    int finished = wait(&status);
    printf("ps with pid = %d have finished with code = %d\n", finished, status);
}
int main(int argc, char** argv) {
    int pid = fork();
    if (pid == -1) {
        fprintf(2, "failed to fork");
        return 1;
    } 
    if (pid == 0) {
        child_code();
        return 1;
    }
    parent_code(argc, argv, pid);
    return 0;
}