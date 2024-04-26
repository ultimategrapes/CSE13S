#include<stdio.h>
#include "cse13s_random.h"
#include "names.h"
#include <stdbool.h>

int main(void){
int num_players = 3;
printf("Number of players(3 to 11)? ");
int scanf_result = scanf("%d", &num_players);
if (scanf_result < 1 || num_players < 3 || num_players > MAX_PLAYERS) {
	fprintf(stderr, "Invalud number of players. Using 3 instead.\n");
	num_players = 3;
}
unsigned seed = 4823;
printf("Random-number seed? ");
scanf_result = scanf("%u", &seed);
if (scanf_result < 1) {
	fprintf(stderr, "Invalid seed. Using 4823 instead.\n");
}



}






