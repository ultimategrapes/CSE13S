#include "hangman_helpers.h"

#include <string.h>

bool is_lowercase_letter(char c) {
    //int letter = (int)(c);
    if ((c >= 'a') && (c <= 'z')) {
        return true;
    } else {
        return false;
    }
}

bool is_valid_secret(const char *secret) {
    if (strlen(secret) > 256) {
        fprintf(stdout, "the secret phrase is over 256 characters\n");
        return false;
    }

    while (*secret != '\0') {
        int current = (int) (*secret);
        if (!(((96 < current) && (current < 123))
                || ((current == 32) || (current == 45) || (current == 39)))) {
            fprintf(stdout, "invalid character: '%c'\n", current);
            printf("the secret phrase must contain only lowercase letters, spaces, hyphens, and "
                   "apostrophes\n");
            return false;
        }

        secret++;
    }
    //printf("false");
    return true;
}

bool string_contains_character(const char *s, char c) {

    while (*s != '\0') {
        if (*s == c) {
            return true;
        }
        s++;
    }

    return false;
}

char read_letter(void) {

    printf("Guess a letter: ");
    char letter;

    letter = (char) getchar();
    getchar();
    //printf("letter int: %d\n", letter);
    return letter;
}
