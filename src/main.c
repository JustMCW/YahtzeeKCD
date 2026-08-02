
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#include "game.h"

const int goal = 1500;

void solo_game() {

	int turn_count = 1;

	int total_score = 0;

	/*
	turn1
	    roll1
	    roll2
	    roll3
	    ...
	turn2
	    roll1
	    ...
	...
	*/

	while (total_score < goal) {

		printf("============ Turn %d ============\n", turn_count);
		printf("[ SCORE ]: %d >\n", total_score);

		int pending_score = 0;
		int dice_left = 6;
		int roll_count = 1;

		// sub rounds
		while (true) {
			// ROLL SOME DICES
			printf("* Pending SCORE: %d\n", pending_score);
			int *rolls = roll_n_dices(dice_left);
			printf("Roll #%d:\n	", roll_count);
			sleep(1);
			for (int d = 0; d < dice_left; d++) {
				printf(" [%d]", rolls[d]);
			};
			printf(".\n\n");

			// Check if you're dead
			if (is_busted(rolls, dice_left)) {
				printf("* BUSTED, how unforunate! \n");
				pending_score = 0;
				sleep(2);
				break;
			}

			// USER INPUT

			bool valid_input = true;
			int number_of_selected = 0;
			int score_gained = 0;

			// Ask user what to keep (loop until we get a valid response)
			do {
				number_of_selected = 0;
				valid_input = true;

				printf(">> Select which one to keep (seperate by space): ");
				char user_input[20];
				fgets(user_input, 20, stdin); // Careful with buffer overflow.

				int selected_dices[6] = {0};

				// split by space
				char *t = strtok(user_input, " ");
				while (t != NULL) {

					int selected_N = *t - '0'; // ((int)a) - ((int)'0')

					// printf("%s %d\n", t, selected_N);
					t = strtok(NULL, ", ");

					selected_dices[number_of_selected] = selected_N;

					number_of_selected++;

					// Don't select more than 6
					if (number_of_selected >= dice_left)
						break;
				}

				/*
				    To validate input, 3 things:
				    1. Dice number are normal (1-6)
				    2. Selected ones agctually is present in the roll
				    3. Lastly it must also score something
				*/
				bool selected[6] = {false};

				for (int i = 0; i < dice_left; i++) {
					int selected_d = selected_dices[i];
					if (selected_d == 0)
						break;

					// special case
					// if (selected_d == -38) {

					// 	valid_input = false;
					// 	break;
					// }

					if (selected_d > 6 || selected_d < 1) {
						printf("[x] Invalid input! (1<dice<6), got [%d]...\n",
						       selected_d);
						valid_input = false;
						break;
					}

					// try to find it and confirm it is not selected
					bool found = false;
					for (int j = 0; j < dice_left; j++) {
						if (rolls[j] == selected_d && !selected[j]) {
							selected[j] = true; // so you can't sent two 5s for
							                    // just rolling 1.
							found = true;
							break;
						}
					}

					if (!found) {
						printf("[x] Invalid input! You didn't roll that amount of "
						       "[%d]... \n",
						       selected_d);
						valid_input = false;
						break;
					}

					// printf("%d ", selected_d);
				}

				if (!valid_input) {
					continue;
				}
				score_gained =
				    compute_score(selected_dices, number_of_selected);
				if (score_gained == 0) {
					printf("[x] Your combination doesn't score!\n");
					valid_input = false;
					continue;
				}

			} while (!valid_input);

			printf("* +%d (pending)\n", score_gained);
			pending_score += score_gained;
			free(rolls);

			dice_left -= number_of_selected;
			if (dice_left == 0) {
				dice_left = 6;
				printf("* Used up all dice, you got 6 dices again!");
			}

			// Keep rolling?
			printf(">> Keep rolling? [y/N]: ");
			char keep_rolling_s[3];
			fgets(keep_rolling_s, 1, stdin);
			scanf("%s", keep_rolling_s);

			if (keep_rolling_s[0] == 'n' || keep_rolling_s[0] == 'N') {
				printf("* You banked your points!\n\n");
				sleep(2);
				break;
			}

			printf("* You keep rolling...\n");
			roll_count += 1;
		}

		printf("\n* Turn summary: +%d!\n", pending_score);
		total_score += pending_score;
		turn_count += 1;

		sleep(1);
	}

	printf("++++++++++++++++++++++++\n");
	printf("You reached the goal after %d turns.\n", turn_count);
	printf("Your final score: %d\n", total_score);
	printf("Good game! And thanks for playing :>\n");
}

int main(void) {

	// Seed the random!
	srand((unsigned int)clock());
	solo_game();

	return 0;
}
