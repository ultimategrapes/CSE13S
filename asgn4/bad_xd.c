#include <ctype.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
int main(int argc, char **argv) {
    int f = 0, s = 0;
    long r;
    if (!((argc == 1) || ((argc == 2) && ((f = open(argv[1], O_RDONLY)) > 0)))) {
        exit(1);
    }
    do {
        unsigned char y[16];
        int e = 0, p = 0, i = -1;
        while ((e < 16) && (r = read(f, y + e, (unsigned long) (16 - e))) > 0) {
            e += r;
        }
        if (e) {
            printf("%08x: ", s);
            while (i++ < e - 1) {
                printf("%02x", y[i]);
                p += 2;
                if (i % 2) {
                    printf(" ");
                    p++;
                }
            }
            while (p++ < 41) {
                printf(" ");
            }
            for (i = 0; i < e; i++) {
                printf("%c", isprint(y[i]) ? y[i] : '.');
            }
            printf("\n");
        }
        s += 16;
    } while (r > 0);
    close(f);
}
