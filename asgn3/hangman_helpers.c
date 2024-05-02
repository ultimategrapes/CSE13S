#include "hangman_helpers.h"
#include <ctype.h>
#include <string.h>
bool is_lowercase_letter(char c) {
	int letter = (int)(c);	
	if (isupper(letter) > 0){
		return false;
	}	
	return true;
}

bool is_valid_secret(const char *secret) {
	int characters = 0;
	if (strlen(secret) > 256){
		fprintf(stdout, "the secret phrase is over 256 characters\n");
		return false;
        }
	while (*secret != '\0'){
		int current = (int)(*secret);
		if(!( ((96 < current) && (current < 123)) || (current == 32) || (current == 45) || (current == 39) )){
			fprintf(stdout, "invalid character: '%c'\n", current);
			printf("the secret phrase must contain only lowercase letters, spaces, hyphens, and apostrophes\n");
			return false;

		}

		characters++;
				
		//printf("%d",current);

		secret++;
	}

	if (characters > 256){
		return false;
	}

	return true;

}

bool string_contains_character(const char *s, char c) {	
	
	while (*s != '\0'){
		if(*s == c){
		return true;
		}
		s++;

	}

	return false;
}


char read_letter(void) {
	char letter;
	printf("Guess a letter: ");
	scanf(" %c", &letter);
	return letter;



}

