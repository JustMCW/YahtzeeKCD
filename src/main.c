
#include <stdio.h>
#include <stdlib.h>
#include "game.h"

int main(void) {
	for (int i=1; i<10; i++) {
		int number_of_dices = 5;
		int *dices = roll_n_dices(number_of_dices);
		int points = compute_score(dices, number_of_dices);

		printf("You rolled: ");
		for (int d=0; d<number_of_dices; d++) {
			printf("%d, ", dices[d]);
		};
		printf("and scored %d points!\n", points);
		free(dices);
	}


	return 0;
} 
