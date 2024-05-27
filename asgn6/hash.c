#include "hash.h"

#include "badhash.h"

#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
Hashtable *hash_create(void) {
    Hashtable *h = (Hashtable *) malloc(sizeof(Hashtable));
    if (h == NULL) {
        return NULL;
    } else {
        for (int i = 0; i < HASHSIZE; i++) {
            h->buket[i] = list_create();
        }
    }
    return h;
}

bool hash_put(Hashtable *h, char *key, int val) {
    int hashed = (int) hash(key) % 10;

    item *i = malloc(sizeof(item));
    if (i == NULL) {
        return false;
    }
    strcpy(i->key, key);
    i->id = val;
    list_remove(h->buket[hashed], cmp, i);
    list_add(h->buket[hashed], i);
    free(i);
    return true;
}

int *hash_get(Hashtable *h, char *key) {
    //printf("STARTING HASHGET\n");
    int hashed = (int) hash(key) % 10;

    item current;

    strcpy(current.key, key);

    item *find = list_find(h->buket[hashed], cmp, &current);
    //printf("ITEM IS: %d\n", find->id);
    if (find == NULL) {
        return NULL;
    } else {
        return &(find->id);
    }
}

void hash_destroy(Hashtable **h) {
    if (h != NULL && *h != NULL) {
        for (int i = 0; i < HASHSIZE; i++) {
            list_destroy(&((*h)->buket[i]));
        }
        free(*h);
        *h = NULL;
    }
}
