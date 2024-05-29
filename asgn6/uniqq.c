#include "badhash.h"
#include "hash.h"

#include <ctype.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main(void) {
    Hashtable *h = hash_create();
    char line[1024];
    int uniqq = 0;
    int num = 1;

    while (fgets(line, sizeof(line), stdin)) {
        line[strcspn(line, "\n")] = '\0';
        if (hash_get(h, line) == NULL) {
            if (!hash_put(h, line, num)) {
                hash_destroy(&h);
                perror("Error inserting into hash table");
                return -1;
            }
            //printf("%s\n", line);
            uniqq++;
        }
    }
    hash_destroy(&h);
    printf("%d\n", uniqq);
}
