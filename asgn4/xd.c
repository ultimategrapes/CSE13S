#include <ctype.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
int main(int argc, char **argv) {
    int fd = 0;
    if (argc == 1) {
        fd = 0;
    } else if (argc == 2) {
        char *filename = argv[1];
        fd = open(filename, O_RDONLY);
        if (fd == -1) {
            exit(1);
        }
    } else {
        exit(1);
    }
    ssize_t res = 0;
    int first = 0;
    do {
        unsigned char buffy[16];
        int res1 = 0;
        while (res1 < 16) {
            res = read(fd, buffy + res1, (unsigned long) (16 - res1));
            res1 += res;
            if (res <= 0) {
                break;
            }
        }
        if (res1 == -1) {
            exit(1);
        } else if (res1 > 0) {
            printf("%08x: ", first);
            int index = 0;
            int printedindex = 0;
            for (int i = 0; i < res1; ++i) {
                unsigned current = (unsigned) buffy[i];
                if ((index < 1)) {
                    printf("%02x", current);
                    index++;
                    printedindex += 2;
                } else {
                    printf("%02x ", current);
                    index = 0;
                    printedindex += 3;
                }
            }
            printedindex = 40 - printedindex;
            for (int printed = 0; printed < printedindex; printed++) {
                printf(" ");
            }
            printf(" ");
            for (int i = 0; i < res1; ++i) {
                printf("%c", isprint(buffy[i]) ? buffy[i] : '.');
            }
            printf("\n");
        } else {
        }
        first += 16;
    } while (res > 0);
    res = close(fd);
    if (res == -1) {
        exit(1);
    }
    return 0;
}
