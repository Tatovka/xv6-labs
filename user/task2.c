#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int fdprint(int fd, char* str) {
    int l = strlen(str);
    while (l) {
        int bytes = write(fd, str, l);
        if (bytes == -1) return -1;
        l -= bytes;
        str += bytes;
    } 
    return 0;
}

void close_strict(int fd) {
    if(close(fd) == -1) {
        fprintf(2, "failed to close fd");
        exit(1);
    }
}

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
        close_strict(0);
        if (dup(p[0]) == -1) {
            fprintf(2, "failed to dup pipe fd");
            return 1;
        }
        close_strict(p[0]);
        close_strict(p[1]);
        char* argv[] = {"/wc", 0};
        exec("/wc", argv);

        fprintf(2, "failed to exec /wc");
        return 1;
    } 

    close_strict(p[0]);
    for (int i = 0; i < argc; ++i) {
        if (fdprint(p[1], argv[i]) != -1 
            && fdprint(p[1], "\n") != -1) {
            continue;
        }
        fprintf(2, "failed writing to the pipe");
        close_strict(p[1]);
        wait(0);
        return 1;   
    }
    close_strict(p[1]);
    wait(0);
    return 0;
}