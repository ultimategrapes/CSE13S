#include <ctype.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

/*
* After compiling this program, run it with a filename, like this:
*
*         readfile filename
*
* Within main(), argv[0] points to "readfile" (the name of the program)
* and argv[1] points to the filename.  argc == 2 (the number of args).
*
* Or, run the program like this:
*
*         readfile
*
* Within main(), argv[0] points to "readfile" and argc == 1.  There is no
* filename, and so read from stdin (standard input).
*/

int main(int argc, char **argv) {
    int fd = 0;
    char *filename;

    if (argc == 1) {
        // $ readfile
        fd = 0; // The file descriptor 0 is stdin.
    } else if (argc == 2) {
        // $ readfile filename
        filename = argv[1];

        /*
        * now the filename is argv[1]
        */
        fd = open(filename, O_RDONLY);

        if (fd == -1) {
            //printf("Can't open file %s\n", filename);
            exit(1);
        }
    } else {
        //printf("Usage: readfile filename\n");
        //printf("       readfile             (reads from stdin)\n");
        exit(1);
    }

    int res = 0;
    int first = 0;

    do {
        /*
        * now we can use fd to read the file
        */
        unsigned char buffy[16];
        int res1 = 0;
        //printf("%d", first);
        /*
        * res = the number of bytes read into buffy
        *       or 0 for end-of-file
        *       or -1 for error
        */
        while (res1 < 16) {
            //printf("fd: %d\n", fd);
            //printf("first res: %d\nfirst res1: %d\n", res, res1);
            res = read(fd, buffy + res1, 16 - res1);
            res1 += res;
            //printf("second res: %d\nsecoond res1: %d\n", res, res1);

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
                //printf("unsigned: %u\n", current);
                //if (isprint(buffy[i]) != 0){
                if ((index >= 0) && (index < 1)) {
                    //printf("%c", isprint(buffy[i]) ? buffy[i] : '.');
                    printf("%02x", current);
                    index++;
                    printedindex += 2;
                } else {
                    //printf("%c ", isprint(buffy[i]) ? buffy[i] : '.');
                    printf("%02x ", current);
                    index = 0;
                    printedindex += 3;
                }

                //}

                //printf("hex: %02x ", buffy[i]);
            }
            //printf("%d", printedindex);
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
            // end of file--do nothing
        }
        first += 16;
    } while (res > 0);

    /*
    * Close the file descriptor so that your program can open more files.
    * It actually isn't necessary if your program opens only a few files,
    * but it's best to close them anyway.
    */
    res = close(fd);

    if (res == -1) {
        //printf("Yikes! Error during close.\n");
        exit(1);
    }

    return 0;
}
