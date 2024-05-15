#include "stack.h"

#include <stdio.h>
#include <string.h>
double stack[STACK_CAPACITY];

int stack_size;

bool stack_push(double item) {
    if (stack_size == STACK_CAPACITY) {
        return false;
    } else {
        stack[stack_size] = item;
        stack_size++;
        return true;
    }
}
bool stack_peek(double *item) {
    if (stack_size != 0) {
        *item = stack[stack_size - 1];
        return true;
    } else {
        return false;
    }
}
bool stack_pop(double *item) {
    if (stack_size != 0) {
        *item = stack[stack_size - 1];
        stack_size--;
        return true;
    } else {
        return false;
    }
}

void stack_clear(void) {
    stack_size = 0;
}

void stack_print(void) {
    printf("stack size: %d\n", stack_size);
    printf("jojo\n");
    if (stack_size == 0) {
        return;
    }

    printf("%.10f", stack[0]);
    for (int i = 1; i < stack_size; i++) {
        printf(" %.10f", stack[i]);
    }
}
