#include "hangman_helpers.h"

#include <stdio.h>
#include <string.h>
bool string_contains_character(const char *s, char c);

char read_letter(void);
int find_index(char *s, char c);
int count_diff_chars(char *s, int length);
void sort(char *c, int length);
void print_entire_thing(char *printed);
void print_progress(char progress[], char *secret, int length0);
void update_incorrects(char c, int index);
void update_corrects(char c, int index);
void count_nonguess(const char *printed);
bool game_over(const char *secret_word, int end_length, int num_dupe);
//argc is the amount of inputs
//argv is a list of the inputs but the first item is the name of the function

//arrayof incorrect guesses
char incorrect_guesses[26];
char correct_guesses[26];
int num_of_special = 0;

int main(int argc, char **argv) {
    //argc printing
    int arrr = argc;
    arrr++;
    //printf("argc is: %d\n", arrr);

    //argv printing (secret word)
    char *secret_word = argv[1];
    //printf("The secret word is %s", secret_word);
    if (!is_valid_secret(secret_word)) {
        return 1;
    }
    is_valid_secret(secret_word);

    //get length of the secret word
    int secret_length = (int) (strlen(secret_word)); //not including null term
    //printf("Length is: %d\n", secret_length);
    char progress[secret_length + 1];
    //print_progress(progress, secret_word, secret_length);

    //duplicate getting
    int duplicates = 0;
    duplicates = count_diff_chars(secret_word, secret_length);
    //printf("unique characters:  %d many\n", duplicates);
    //printf("length of secret word is: %d\n", secret_length);
    count_nonguess(secret_word);
    //printf("there are %d non guessable letters\n", num_of_special);
    //int doop = secret_length - num_of_special - duplicates;
    //int guessable = secret_length - doop;
    //printf("There are %d guessable letters\n", guessable);

    int i = 0;
    int correct = 0;
    int incorrect = 0;
    int hangman_index = 0;
    count_nonguess(secret_word);

    while (!(game_over(secret_word, secret_length, duplicates))) {
        //print length of word, length of things that arent counted in word and the first hanger

        printf("%s", arts[incorrect]);
        printf("\n");

        //reading the character and printing what you entered
        printf("    Phrase: ");
        print_progress(progress, secret_word, secret_length);
        printf("%s\n", progress);
        printf("Eliminated: ");

        sort(incorrect_guesses, (int) (strlen(incorrect_guesses)));
        printf("%s\n", incorrect_guesses);
        printf("\n");
        if ((strlen(incorrect_guesses) >= 6)) {
            //you lost
            printf("You lose! The secret phrase was: %s\n", secret_word);
            break;
        } else {
            //      printf("%s\n", arts[incorrect]);
        }

        char current_letter = read_letter();
        //printf("You entered: %c\n", current_letter);

        bool good_guess = false;
        while (good_guess == false) {
            if (!(((int) (current_letter) < 123) && ((int) (current_letter) > 96))) {
                current_letter = read_letter();
            }
            if (((string_contains_character(correct_guesses, current_letter))
                    || (string_contains_character(incorrect_guesses, current_letter)))
                || !(((int) (current_letter) < 123) && ((int) (current_letter) > 96))
                || (current_letter == punctuation[0])) {
                current_letter = read_letter();
            } else if (is_lowercase_letter(current_letter) != true) {
            } else {
                good_guess = true;
            }
        }

        //check if youve already guess it
        if (string_contains_character(correct_guesses, current_letter)) {
            //		printf("You already guessed %c one (correct)\n", current_letter);
        } else if (string_contains_character(incorrect_guesses, current_letter)) {
            //	printf("you already guessed %c one (incorrect)\n", current_letter);
        }

        //if it has the word, print has
        else if ((string_contains_character(secret_word, current_letter) == true)
                 && incorrect != 6) {
            //	printf("has\n");
            update_corrects(current_letter, correct);
            correct++;

        }

        else {
            if (incorrect != 6) {
                update_incorrects(current_letter, incorrect);
                incorrect++;
                hangman_index++;
            }
        }

        i++;
        //printf("length of incorrect guesses is: %lu\n", strlen(incorrect_guesses));
        //printf("Correct Guesses: ");
        //print_entire_thing(correct_guesses);
        //if (game_over(secret_word, secret_length, duplicates) == true){
        //	printf("game over\n");
        //}
        //else{
        //	printf("not game over\n");
        //}
    }
    //printf("%s", progress);
    if (game_over(secret_word, secret_length, duplicates)) {
        printf("%s", arts[incorrect]);
        printf("\n    Phrase: ");
        print_progress(progress, secret_word, secret_length);
        printf("%s\n", progress);
        printf("Eliminated: ");

        sort(incorrect_guesses, (int) (strlen(incorrect_guesses)));
        printf("%s\n", incorrect_guesses);
        printf("\n");

        printf("You win! The secret phrase was: %s\n", secret_word);
    }
}
void print_progress(char progress[], char *secret, int length0) {
    for (int i = 0; i < length0; i++) {
        if ((int) (*secret) < 97) {

            for (int special = 0; special < 3; special++) {
                if (*secret == punctuation[special]) {
                    progress[i] = *secret;
                }
            }
        } else if (string_contains_character(correct_guesses, *secret)) {
            progress[i] = *secret;
        } else {

            progress[i] = '_';
        }
        secret++;
    }
    progress[length0] = '\0';
}

bool game_over(const char *secret_word, int end_length, int num_dupe) {
    if (num_dupe == (int) (strlen(correct_guesses))) {
        return true;
        end_length = end_length + 0;

    } else {
        return false;
    }
    secret_word++;
}

void update_incorrects(char c, int index) {
    incorrect_guesses[index] = c;
}
void update_corrects(char c, int index) {
    correct_guesses[index] = c;
}

void print_entire_thing(char *printed) {
    while (*printed != '\0') {
        printf("%c", *printed);
        printed++;
    }
    printf("\n");
}
void count_nonguess(const char *printed) {
    while (*printed != '\0') {
        if ((int) (*printed) < 97) {

            for (int special = 0; special < 3; special++) {
                if (*printed == punctuation[special]) {
                    num_of_special++;
                }
            }
        }
        printed++;
    }
}
int find_index(char *s, char c) {
    int index = 0;
    while (*s != '\0') {
        if (*s == c) {
            return index;
        } else {
            index++;
        }
        s++;
    }
    return index;
}

int count_diff_chars(char *s, int length) {
    //int result = 0;
    char repeated[20] = { 0 };
    int index = 0;
    for (int i = 0; i < length - 1; i++) {
        int repeats = 0;
        for (int k = 0; k < length; k++) {
            if ((s[i] != s[k]) && !string_contains_character(punctuation, s[k])
                && !string_contains_character(repeated, s[k])) {
                repeated[index] = s[k];
                repeats++;
                index++;
            }
        }
    }

    //printf("%s\n", repeated);
    int reps = (int) (strlen(repeated));
    if (reps == 0) {
        return 1;

    } else {
        return reps;
    }
}

void sort(char *s, int length) {
    char temporary;
    for (int i = 0; i < length - 1; i++) {
        for (int k = i + 1; k < length; k++) {
            if (s[i] > s[k]) {
                temporary = s[i];
                s[i] = s[k];
                s[k] = temporary;
            }
        }
    }
}
