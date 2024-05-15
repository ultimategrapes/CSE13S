#include "operators.h"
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
int main(void) {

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

    while (true) {
        //for(int z = 0; z < 1; z++){
        stack_clear();
        char current[256];
        fprintf(stderr, "> ");
        if (fgets(current, sizeof(current), stdin) == NULL || feof(stdin)) {
            // Exit the loop if EOF or error encountered
            break;
        };

        //printf("---- you have typed in: %s\n", current);
        double currentdouble;
	/*printf("----size of current is: %d\n", iterate(current)); 
        newline();
	newline(); */
	
	//iterating through the input
        for (int i = 0; (current[i] != '\0') && (current[i] != '\n') && i <= iterate(current); i++) {
            //does not iterate through spaces
            //printf("---> for loop iterating for  %d  time\n", i); 
		if (current[i] != ' ') {
                //printf("---- iterating current[i]: %c\n", current[i]);

                const char *constcurrent = &current[i];
                if (parse_double(constcurrent, &currentdouble)) {
			//incrament if greater than 10
                    if (currentdouble > 9) {
                        //printf("---- input %f is  greater than 10\n", currentdouble);
                        i++;
                    }
                    //printf("---- current[i] can be double and is now (added to stack): %.10f\n",currentdouble);
                    stack_push(currentdouble);
                } else {
                    //operator found
                    //recent pop would be right
                    char operator_char = current[i];
                    //double popped;
                    double left;
                    double right;
                    double result;
                    //printf("---- not a double: %c\n", current[i]);
                    //printf("---- operator is: %c\n", operator_char);
                    assert(stack_pop(&left));
		
		    //printf("---- left: %f\n", left);
			//printf("stack size: %d", stack_size);
		if (stack_size > 0){

                    assert(stack_pop(&right));
		    //printf("---- right: %f\n", right);
		}

                    if (binary_operators[(unsigned char) operator_char]) {
                        result = binary_operators[(unsigned char) operator_char](left, right);
                        //printf("result: %f\n", result);
			printf("%.10f\n", result);
			stack_push(result);
                    }
		    else if (my_unary_operators[(unsigned char) operator_char]){
			result = my_unary_operators[(unsigned char) operator_char](left);
			//printf("result: %f\n", result);
			printf("%.10f\n", result);
			stack_push(result);	
		    }
                } 
            }
		/*
	    	printf("---- stack is: ");
        	stack_print();
		newline();
		printf("---- i ends with: %d", i);
        	newline();
		newline();
		*/
	}

        /*double peeked;
        bool success_peeked = stack_peek(&peeked);
        if (success_peeked) {

            //printf("peeked: %f\n", peeked);
            printf("pluss");

        } else {
            printf("nonopeek\n");
        }
	*/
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

int iterate(char bob[256]){
	int times = 0;
	for(int i = 0; (bob[i] != '\0') && (bob[i] != '\n'); i++){
		times++;
	}
	return times;
}
