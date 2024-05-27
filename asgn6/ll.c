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
    if (n != NULL) {
        n->data = *i;
        n->next = NULL;
        if (l->head == NULL) {
            l->head = n;
            l->tail = n;
            return true;

        } else {
            l->tail->next = n;
            l->tail = n;
        }
        return true;
    }
    return false;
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

    Node *current = (*ll)->head;
    Node *nnext;
    while ((current != NULL) && (*ll != NULL)) {
        nnext = current->next;
        free(current);
        current = nnext;
    }
    free(*ll);
    *ll = NULL;
}
void list_remove(LL *ll, bool (*cmpfn)(item *, item *), item *iptr) {
    if (ll->head != NULL) {
        Node *previous = NULL;
        Node *current = ll->head;
        while (current != NULL) {
            if (cmpfn(&current->data, iptr)) {
                if (previous == NULL) {
                    ll->head = current->next;
                    if (current->next == NULL) {
                        ll->tail = NULL;
                    }
                } else if (previous != NULL) {
                    previous->next = current->next;
                    if (current->next == NULL) {
                        ll->tail = previous;
                    }
                }
                free(current);
                return;
            }
            previous = current;
            current = current->next;
        }
        return;
    }
}
