#include <ctype.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
int main(int argc, char **argv) {
    int f = 0;
    if (argc == 1) {
        f = 0;
    } else if (argc == 2) {
        char *l = argv[1];
        f = open(l, O_RDONLY);
        if (f == -1) {
            exit(1);
        }
    } else {
        exit(1);
    }
    int r = 0;
    int s = 0;
    do {
        unsigned char y[16];
        int e = 0;
        while (e < 16) {
            r = read(f, y + e, 16 - e);
            if (r <= 0) {
                break;
            }
            e += r;
        }
        if (e > 0) {
            printf("%08x: ", s);
            int p = 0;
            for (int i = 0; i < e; ++i) {
                printf("%02x", y[i]);
                p += 2;
                if (i % 2 != 0) {
                    printf(" ");
                    p++;
                }
            }
            for (int d = 0; d < 41 - p; d++) {
                printf(" ");
            }
            for (int i = 0; i < e; ++i) {
                printf("%c", isprint(y[i]) ? y[i] : '.');
            }
            printf("\n");
        } 
        s += 16;
    } while (r > 0);
    r = close(f);
    return 0;
}
