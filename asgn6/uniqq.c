#include "badhash.h"
#include "hash.h"

#include <ctype.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main(int argc, char **argv) {
    (void) argc;
    FILE *file = fopen(argv[1], "r");
    Hashtable *h = hash_create();
    char line[1024];
    int uniqq = 0;
    int num = 1;

    while (fgets(line, sizeof(line), file)) {
        line[strcspn(line, "\n")] = '\0';
        if (hash_get(h, line) == NULL) {
            if (!hash_put(h, line, num)) {
                fclose(file);
                hash_destroy(&h);
                perror("Error inserting into hash table");
                return -1;
            }
            uniqq++;
        }
    }
    fclose(file);
    hash_destroy(&h);
    printf("%d", uniqq);

    return 0;
}
