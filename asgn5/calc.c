#include "operators.h"
#include "stack.h"

#include <stdio.h>

int read_int(void);

int main(void) {
    double negabs = Abs(-2.0);
    double posabs = Abs(2.0);
    printf("testing absolute value with -2.0: %.10f\n", negabs);
    printf("testing absolute value with 2.0: %.10f\n", posabs);

    double sqrt4 = Sqrt(16.0);
    printf("tesiing Sqrt with 16.0: %.10f\n", sqrt4);

    int factorialed = factorial(3);
    printf("testing factorial with 3: %d\n", factorialed);

    double sinsin = Sin(7);
    printf("testing sin with 7: %f\n", sinsin);

    double sinsi = Sin(.5);
    printf("testing sin with .5: %f\n", sinsi);

    printf("--------------\n");

    stack_push(posabs);
    stack_push(sqrt4);
    stack_push(negabs);
    double *peek = &posabs;
    stack_peek(peek);

    stack_print();
}

int read_int(void) {

    printf("> ");
    int num;
    num = getchar();
    getchar();
    //printf("current num: %d\n", num);
    return num;
}
