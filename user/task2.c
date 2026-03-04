#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char** argv) {
    int p[2];
    if (pipe(p) == -1) {
        fprintf(2, "failed to open pipe");
        return 1;
    }

    int pid = fork();
    if (pid == -1) {
        fprintf(2, "failed to fork");
        return 1;
    } 

    if (pid == 0) {
        close(0);
        if (dup(p[0]) == -1) {
            fprintf(2, "failed to dup pipe fd");
            return 1;
        }
        close(p[0]);
        close(p[1]);
        char* argv[] = {"/wc", 0};
        exec("/wc", argv);

        fprintf(2, "failed to exec /wc");
        return 1;
    } 

    close(p[0]);
    for (int i = 0; i < argc; ++i) {
        fprintf(p[1], "%s\n", argv[i]);
    }
    close(p[1]);
    wait(0);
    return 0;
}