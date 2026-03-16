#include <unistd.h>
#include <stdio.h>
#include <sys/wait.h>
#include <string.h>
#include <stdlib.h>
 
int fdprint(int fd, char* str) {
    size_t l = strlen(str);
    while (l) {
        int bytes = write(fd, str, l);
        if (bytes == -1) return -1;
        l -= bytes;
        str += bytes;
    } 
    return 0;
}

int fdread(int fd, char* buf, int size) {
    int readL = 0;
    while(size > readL) {
        int bytes = read(fd, buf + readL, size - readL);
        if (bytes == -1) return -1;
        if (bytes == 0) return readL;
        readL += bytes;
    }
    return readL;
}

void close_strict(int fd) {
    if(close(fd) == -1) {
        perror("failed to close fd");
        exit(1);
    }
}

int child_code() {
    const int BUFSIZE = 1024;
    char buf[BUFSIZE + 1];
    int readL;
    do {
        readL = fdread(0, buf, BUFSIZE);
        if (readL == -1) {
            perror("failed reading from pipe");
            return 1;
        }
        buf[readL] = 0;
        printf("%s", buf);
    } while(readL == BUFSIZE);
    return 0;
}

int main(int argc, char** argv) {
    int p[2];
    if (pipe(p) == -1) {
        perror("failed to open pipe");
        return 1;
    }

    int pid = fork();
    if (pid == -1) {
        perror("failed to fork");
        return 1;
    } 

    if (pid == 0) {
        close_strict(0);
        if (dup(p[0]) == -1) {
            perror("failed to dup pipe fd");
            return 1;
        }
        close_strict(p[0]);
        close_strict(p[1]);
        return child_code();
    } 
    
    close_strict(p[0]);
    for (int i = 0; i < argc; ++i) {
        if (fdprint(p[1], argv[i]) != -1 
            && fdprint(p[1], "\n") != -1) {
            continue;
        }
        perror("failed writing to the pipe");
        close_strict(p[1]);
        wait(0);
        return 1;   
    }
    close_strict(p[1]);
    wait(0);
    return 0;
}