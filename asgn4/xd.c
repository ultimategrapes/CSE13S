#include <ctype.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
int main(int argc, char **argv) {
    int f, r, s = 0;
    if (argc == 2) {
        if ((f = open(argv[1], O_RDONLY)) < 0) {
            exit(1);
        }
    } else {
        exit(1);
    }
    do {
        unsigned char y[16];
        int e = 0, p = 0, i = 0;
        while (e < 16) {
            if ((r = read(f, y + e, 16 - e)) <= 0) {
                break;
            }
            e += r;
        }
        if (e > 0) {
            printf("%08x: ", s);
            for (; i < e; i++) {
                printf("%02x", y[i]);
                p += 2;
                if (i % 2 != 0) {
                    printf(" ");
                    p++;
                }
            }
            for (i = 0; i < 41 - p; i++) {
                printf(" ");
            }
            for (i = 0; i < e; ++i) {
                printf("%c", isprint(y[i]) ? y[i] : '.');
            }
            printf("\n");
        }
        s += 16;
    } while (r > 0);
    close(f);
}
