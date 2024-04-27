#include<stdio.h>
#include "cse13s_random.h"
#include "names.h"
#include <stdbool.h>
#include <stdlib.h>
#include <ctype.h>
int nameschip[11] = {3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3};
typedef enum {DOT, LEFT, CENTER, RIGHT} Position;
const Position die[6] = {DOT, DOT, DOT, LEFT, CENTER, RIGHT};
Position roll = DOT;
int length = sizeof(nameschip) / sizeof(nameschip[0]);
void moves(int player);
bool gameover(void);
void turns(int turn, int player);
int num_players = 3;
int main(void){ //main function
	//number of players
			     //
	printf("Number of players (3 to 11)? "); //prompt
	int scanf_result = scanf("%d", &num_players); //read the user's response
						      
	if (scanf_result < 1 || num_players < 3 || num_players > MAX_PLAYERS) {
		fprintf(stderr, "Invalid number of players. Using 3 instead.\n");
		num_players = 3; //use 3 if less than 3
	}

	unsigned seed = 4823;
	printf("Random-number seed? ");
	scanf_result = scanf("%u", &seed);

	if (scanf_result < 1) {
		//printf("no");
		fprintf(stderr, "Invalid seed. Using 4823 instead.\n");
	}
		

	
	cse13s_random_seed(seed);
	
	while (gameover() == false){
		for(int num = 0; num < num_players; num++){
			if ((nameschip[num] > 3)&&(gameover()==false)){
				turns(3, num);
			
				printf("%s: ends her turn with %d\n", player_name[num], nameschip[num]);
			}
			else if ((nameschip[num] > 0)&&(gameover()==false)){
				turns(nameschip[num], num);
			
				printf("%s: ends her turn with %d\n", player_name[num], nameschip[num]);
				
			}
			else if (nameschip[num] == 0){
				turns(nameschip[num], num);

			}	
		}
	}
	//find winner
	for (int each = 0; each < num_players; each++){
		if (!(nameschip[each] == 0)){
			printf("%s won!\n", player_name[each]);

		}
	}


}
void turns(int turn, int player){
	for(int t = 0; t < turn; t++){
		if (!(nameschip[player] <= 0) && !(gameover())){
			moves(player);
		}
		for(int j = 0; j < 11; j++){
			//printf("%d", nameschip[j]);
		}
	}
}


void randomroll(void){
	int random_number = (cse13s_random()%6);
	//printf("\nroll is:");
	//printf("%d\n", random_number);

	if (random_number < 3){
		roll = DOT;
	}
	else if (random_number == 3){
		roll = LEFT;
	}
	else if (random_number == 4){
		roll =  CENTER;
	}
	else {
		roll = RIGHT;
	}
}

void moves(int player){
	randomroll();
	if (roll == LEFT){
		if (player == num_players - 1){
			nameschip[0] = nameschip[0] + 1;
			nameschip[player] = nameschip[player] - 1;
		}
		else {
			nameschip[player + 1] = nameschip[player + 1] + 1;
			nameschip[player] = nameschip[player] - 1;
		}
	}
	else if (roll == CENTER){
		nameschip[player] = nameschip[player] - 1;
	}
	else if (roll == RIGHT){
		if (player == 0){
			nameschip[num_players - 1] = nameschip[num_players - 1] + 1;
			nameschip[player] = nameschip[player] - 1;
		}
		else {
			nameschip[player - 1] = nameschip[player - 1] + 1;
			nameschip[player] = nameschip[player] - 1;
		}
	}
	else{
		if (roll == DOT){
			nameschip[player] = nameschip[player];
			
		}
	}	
}
bool gameover(void){
        int zeros = 0;
	//return true;
        for (int i = 0; i < num_players; i++){
                if (nameschip[i] <= 0){
                        zeros++;
                }

	}
        if (zeros == num_players - 1){
                return true;
        }
        return false;
        
}

		


