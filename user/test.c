#include "kernel/types.h"
#include "user/user.h"
#include "kernel/fcntl.h"


#define assert(b, msg) do { \
        if (!(b)) {\
            fprintf(2, msg);\
            exit(1); \
        }\
    } while(0);
    
int main(int argc, char** argv) {
    int buf,res, fd;
    fd = open("null", O_RDWR);
    res = read(fd, 0, 64);
    assert(res == 0, "null read test failed");
    res = write(fd, 0, 64);
    assert(res == 64, "null write test failed");

    fd = open("zero", O_RDWR);
    buf = 0xFFFFFFFF;
    res = read(fd, &buf, 4);
    assert(res == 4 && buf == 0, "zero read test failed");
    res = write(fd, &buf, 4);
    assert(res == -1, "zero write test failed");

    uint64 cnt = 0;
    fd = open("nullstat", O_RDWR);
    assert(read(fd, &cnt, 8) > 0, "nullstat read test failed");
    assert(write(fd, "ABOBAABOBA", 11) > 0, "nullstat write test failed");
    uint64 cnt2;
    assert(read(fd, &cnt2, 8) > 0 && cnt2 == 11 + cnt, "nullstat read test failed");
    assert(read(fd, &cnt2, 5) < 0, "nullstat read test failed");

    fd = open("urandom", O_RDWR);
    int buf2;
    int seed = 12345;
    assert(write(fd, &seed, 4) > 0, "urandom write test failed");
    assert(read(fd, &buf, 4) > 0, "urandom read test failed");
    assert(read(fd, &buf2, 4) > 0, "urandom read test failed");
    assert(buf != buf2, "urandom randomness test failed");
    assert(write(fd, &seed, 4) > 0, "urandom write test failed");
    assert(read(fd, &buf2, 4) > 0, "urandom read test failed");
    assert(buf == buf2, "urandom set seed test failed");
    printf("Correct\n");
    return 0;
}