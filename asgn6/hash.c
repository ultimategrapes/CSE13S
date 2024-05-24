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
    strcpy(i->key, key);
    i->id = val;

    list_add(h->buket[hashed], i);

    return true;
}

int *hash_get(Hashtable *h, char *key) {
    //printf("STARTING HASHGET\n");
    size_t hashed = hash(key);
    //printf("HASHED IS: %d\n",(int) hashed);
    Node current;
    strcpy(current.data.key, key);

    item *find = list_find(h->buket[hashed], cmp, &current.data);
    //printf("ITEM IS: %d\n", find->id);
    if (find == NULL) {
        return NULL;
    } else {
        return &find->id;
    }
}

void hash_destroy(Hashtable **h) {
    Hashtable *temp = *h;
    for (int i = 0; i < 10; i++) {
        LL *current = temp->buket[i];
        list_destroy(&current);
    }
    free(temp);
}
