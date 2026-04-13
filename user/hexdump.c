#include "kernel/types.h"
#include "user/user.h"
#include "kernel/fcntl.h"

int hexdump(int n, char* filename) {
    int N = n;
    int fd = open(filename, O_RDWR);
    if(fd == -1) return -1;
    const int BUFSZ = 64;
    uint8 buf[BUFSZ];
    while(n > 0) {
        int res = read(fd, buf, n);
        if (res < 0) return -1;
        for (int i = 0; i < res; ++i){
            if (buf[i] < 16) printf("0");
            printf("%x ", buf[i]);
        }
        n -= res;
        if (res == 0) break;
    }
    printf("\n");
    return N - n;
}

int main(int argc, char** argv) {
    if (argc < 3) {
        fprintf(2, "expected at least 3 arguments\n");
        return 1;
    }
    char* filename = argv[2];
    int n = atoi(argv[1]);
    if (hexdump(n, filename) < 0) {
        fprintf(2, "failed to read from the given file\n");
        return 1;
    }
    return 0;
}