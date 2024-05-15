#include "operators.h"

#include "stack.h"

#include <assert.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
double operator_add(double lhs, double rhs) {
    return lhs + rhs;
}

double operator_sub(double lhs, double rhs) {
    return lhs - rhs;
}

double operator_mul(double lhs, double rhs) {
    return lhs * rhs;
}

double operator_div(double lhs, double rhs) {
    return lhs / rhs;
}

bool apply_binary_operator(binary_operator_fn op) {
    if (stack_size < 2) {
        return false;
    }
    double lhs;
    double rhs;
    assert(stack_pop(&rhs));
    assert(stack_pop(&lhs));
    double sum = op(lhs, rhs);
    assert(stack_push(sum));
    return true;
}

bool apply_unary_operator(unary_operator_fn op) {
    if (stack_size < 1) {
        return false;
    }

    double x;

    assert(stack_pop(&x));

    double result = op(x);

    assert(stack_push(result));

    return true;
}

bool parse_double(const char *s, double *d) {
    char *endptr;
    double result = strtod(s, &endptr);
    if (endptr != s) {
        *d = result;
        return true;
    } else {
        return false;
    }
}
