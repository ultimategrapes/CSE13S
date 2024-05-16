#include "messages.h"
#include "operators.h"
#include "stack.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
bool moving(const char *token, bool libm);
void newline(void);
float io;
bool error = false;
int main(int argc, char **argv) {
    //const char *token;
    const char *token;
    char *saveptr;
    int opt;
    char line[1024];
    bool libm = false;
    error = false;
    while ((opt = getopt(argc, argv, "mh")) != -1) {
        //	char *token;
        //char*saveptr;
        switch (opt) {
        case 'm': libm = true; break;
        case 'h': printf(USAGE, argv[1]); return 1;
        }

        token = strtok_r(line, " ", &saveptr);
    }

    while (token != NULL && !error) {
        if (!moving(token, libm)) {
            error = true;
        }
        token = strtok_r(NULL, " ", &saveptr);
    }

    //char *token;
    //char *saveptr;
    while (!error) {
        //char *token;
        //char *saveptr;
        //for(int z = 0; z < 1; z++){
        stack_clear();
        char current[256];
        fprintf(stderr, "> ");
        if (fgets(current, sizeof(current), stdin) == NULL) {
            // Exit the loop if EOF or error encountered
            break;
        }
        token = strtok_r(current, " ", &saveptr);
        if (!error) {
            stack_print();
            newline();
        }
    }
}

bool moving(const char *token, bool libm) {
    double num;
    if (parse_double(token, &num)) {
        if (!stack_push(num)) {
            fprintf(stderr, ERROR_NO_SPACE, num);
            error = true;
            //stack_clear();
            return false;
        }
    } else if (strlen(token) == 1) {
        unsigned char op = (unsigned char) token[0];
        if (binary_operators[op]) {
            if (!apply_binary_operator(binary_operators[op])) {
                fprintf(stderr, ERROR_BINARY_OPERATOR);
                error = true;
                //stack_clear();
                return false;
            }

        } else if (my_unary_operators[op] || (libm && libm_unary_operators[op])) {
            unary_operator_fn func = libm ? libm_unary_operators[op] : my_unary_operators[op];
            if (!apply_unary_operator(func)) {
                fprintf(stderr, ERROR_UNARY_OPERATOR);
                error = true;
                return false;
            }

        } else {
            fprintf(stderr, ERROR_BAD_CHAR, op);
            error = true;
            return false;
        }
    } else {
        fprintf(stderr, ERROR_BAD_STRING, token);
        error = true;
    }
    return true;
}

void newline(void) {
    printf("\n");
}
