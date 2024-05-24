#include "ll.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

//this function returns a pointer to a LL structure
LL *list_create(void) {
    LL *l = (LL *) malloc(sizeof(LL));
    if (l == NULL) {
        return NULL;
    }
    //creates an empty list
    l->head = NULL;
    l->tail = NULL;
    return l;
}

bool list_add(LL *l, item *i) {
    Node *n = (Node *) malloc(sizeof(Node));
    if (n == NULL) {
        return false;
    }
    n->data = *i;
    n->next = NULL;
    if (l->head == NULL) {
        l->head = n;
        l->tail = n;
        return true;

    }

    else {
        l->tail->next = n;
        l->tail = n;
    }
    return true;
}

item *list_find(LL *l, bool (*cmpfn)(item *, item *), item *i) {
    Node *n = l->head;
    while (n != NULL) {
        if (cmpfn(&n->data, i)) {
            return &n->data;
        }
        n = n->next;
    }
    return NULL;
}

void list_destroy(LL **ll) {
    LL *temp = *ll;
    Node *current = (temp)->head;
    Node *nnext = NULL;
    while (current != NULL) {
        nnext = current->next;
        free(current);
        current = nnext;
    }
    free(temp);
    Node *tail = (temp)->tail;
    free(tail);
    *ll = NULL;

    return;
}
void list_remove(LL *ll, bool (*cmpfn)(item *, item *), item *iptr) {
    item *temp = list_find(ll, cmpfn, iptr);
    if (temp != NULL) {
        Node *previous = NULL;
        Node *current = ll->head;
        while (current != NULL) {
            if (cmpfn(temp, &current->data)) {
                if (previous == NULL) {
                    ll->head = current->next;
                } else if (previous != NULL) {
                    previous->next = current->next;
                }
                free(current);
                return;
            }
            previous = current;
            current = current->next;
        }
    }

    return;
}
