
#include <ctype.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void funsies(void);
int main(int argc, char **argv) {
    int fd = 0;
    if (argc == 1) {
        fd = 0;
    } else if (argc > 0) {
        char *filename = argv[1];
        fd = open(filename, O_RDONLY);
        if (fd == -1) {
            printf("s");
            exit(1);
        }
    } else {
        exit(1);
    }

	char buffy[1000];
	ssize_t res = 0;
	do{
		int words = 0;
	res = read(fd, buffy, 1000);
		for( int i = 0; i < res; i++){
			if (buffy[i] == '\n'){
				//printf("words bfr reset %d\n", words);
				
				
				
				
				words =0;
			}
			else{
			//printf("%c", buffy[i]);
			words++;
			}

		}


	}while(res>0);
	printf("4");

    return 0;
}

void funsies(void) {
    printf("live laugh love\n");
}
