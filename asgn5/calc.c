#include "operators.h"
#include "messages.h"
#include <stdlib.h>
#include "stack.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
char read_letter(void);
double read_int(void);
void newline(void);
int iterate(char bob[256]);
float io;
int main(int argc, char **argv) {
    /*
    double result;
    char operator_char = '+';
    double left = 16;
    double right = 4;
    if (binary_operators[(unsigned char) operator_char]) {
        result = binary_operators[(unsigned char) operator_char](left, right);
        printf("result: %f\n", result);
    }

    */
	int opt;
	bool libm = false;
	while((opt = getopt(argc, argv, "hm")) != -1){

		switch(opt){
			case 'h': printf(USAGE, argv[1]); return 1;
			case 'm': libm = true; break;
		}
	}
	if (libm){
		printf(" ");
	}
    while (true) {
        //for(int z = 0; z < 1; z++){
        stack_clear();
        char current[256];
        fprintf(stderr, "> ");
        if (fgets(current, sizeof(current), stdin) == NULL || feof(stdin)) {
            // Exit the loop if EOF or error encountered
            break;
        }
        char *saveptr;
        const char *token;
        token = strtok_r(current, " ", &saveptr);
        while (token != NULL) {
            //printf("token: %s\n", token);
            double currentd;
            if (parse_double(token, &currentd)) {
                //printf("---- token doubleified (added to stack): %.10f\n",currentd);
                stack_push(currentd);
            } else {
                int operator_char = (int) token[0];
                double left;
                double right;
                double result;
                assert(stack_pop(&right));
                if (stack_size > 0) {
                    assert(stack_pop(&left));
                }
                if (binary_operators[(unsigned) operator_char]) {
                    result = binary_operators[(unsigned char) operator_char](left, right);
                    //printf("result: %f\n", result);
                    //       printf("%.10f\n", result);
                    stack_push(result);
                } else if (my_unary_operators[(unsigned) operator_char]) {
                    result = my_unary_operators[(unsigned char) operator_char](right);
                    
		    
		    //printf("result: %f\n", result);
                    //         printf("%.10f\n", result);
                    stack_push(result);
                }
            }
            token = strtok_r(NULL, " ", &saveptr);
        }
        	stack_print();
	newline();
    }
}

void newline(void) {
    printf("\n");
}

char read_letter(void) {

    printf(">  ");
    char letter;
    scanf("%c", &letter);
    //letter = (char) getchar();
    //getchar();
    //printf("letter int: %d\n", letter);
    return letter;
}

int iterate(char bob[256]) {
    int times = 0;
    for (int i = 0; (bob[i] != '\0') && (bob[i] != '\n'); i++) {
        times++;
    }
    return times;
}
