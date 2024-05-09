#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(int argc, char **argv) {
    int fd = 0;
    int b = 16;
    if (argc == 2 && (fd = open(argv[1], O_RDONLY)) == -1)
        exit(1);
    else if (argc != 1)
        exit(1);
    int f = 0;
    ssize_t r;
    do {
        unsigned char buf[b];
        ssize_t s = 0;
        while (s < b && (r = read(fd, buf + s, b - s)) > 0)
            s += r;
        if (s == -1)
            exit(1);
        else if (s > 0) {
            printf("%08x: ", f);
            for (int i = 0; i < s; ++i)
                printf("%02x ", buf[i]);
            for (int i = 0; i < (b - s) * 3; ++i)
                printf(" ");
            printf(" ");
            for (int i = 0; i < s; ++i)
                printf("%c", isprint(buf[i]) ? buf[i] : '.');
            printf("\n");
        }
        f += s;
    } while (r > 0);
    if (close(fd) == -1)
        exit(1);
    return 0;
}
