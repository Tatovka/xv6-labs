#include "kernel/types.h"
#include "user/user.h"
#include "kernel/fcntl.h"

int ctoi(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}
int hextoi(char* str) {
    int s1, s2;
    s1 = ctoi(str[0]);
    s2 = ctoi(str[1]);
    if (s1 < 0 || s2 < 0) return -1;
    return (s1 << 4) + s2;
}

int hexwrite(char* str, char* filename) {
    int n = strlen(str);
    int bufSize = n / 2 + n % 2;
    char* buf = (char*) malloc(bufSize);
    char* BUF = buf;
    if (buf == 0) {
        fprintf(2, "failed to allocate buffer\n");
        return -1;
    }

    int fd = open(filename, O_RDWR);
    if(fd == -1) {
        fprintf(2, "failed to open file\n");
        return -1;
    }
    if (n % 2 == 1) {
        if (str[0] < '0' || str[0] > 'F')  {
            fprintf(2, "wrong hex format\n");
            return -1;
        }
        char tBuf[2] = {'0', str[0]};
        char byte = hextoi(tBuf);
        if (byte < 0) {
            fprintf(2, "wrong hex format\n");
            return -1;
        }
        buf[0] = byte;
        n--;
        str++;
        buf++;
    }
    for (int i = 0; i < n; i += 2) {
        int byte = hextoi(str + i);
        if (byte < 0) {
            fprintf(2, "wrong hex format\n");
            return -1;
        }
        buf[i / 2] = byte;
    }
    while (bufSize > 0) {
        int res = write(fd, BUF, bufSize);
        if (res < 0) {
            fprintf(2, "unable write to file\n");
            return -1;
        }
        bufSize -= res;
    }
    return bufSize;
}

int main(int argc, char** argv) {
    if (argc < 3) {
        fprintf(2, "expected at least 3 arguments\n");
        return 1;
    }
    if (hexwrite(argv[1], argv[2]) < 0) return 1;
    return 0;
}