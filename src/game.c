#include <stdlib.h>

// Reference:
// https://kingdom-come-deliverance.fandom.com/wiki/Dice/KCD2

/*
Plan and what to implement:
- Make a functional game, via the CLI first.
- Ways to check for busted automatically. (2^6 is only 64)
	. but i am sure there is a more efficent way.
	. simply check for each pattern no?
	. 

And maybe make a UI too?
All of these are gonna take awhile~
- 

*/

struct player_state {
	int points;
	int pending_points;
};

struct game_state {
	int turn;
	struct player_state player1;
	struct player_state player2;
};

struct dice_state {
	int dices_left;
};


int roll_dice() {
	return (int) (random() % 6) + 1;
}


// remember to free dices
int *roll_n_dices(int n) {
	int *dices = malloc(sizeof(int) * n);

	for (int i=0; i<n; i++) {
		dices[i] = roll_dice();
	};

	return dices;
}


/* Return 1 if busted, 0 if not.
Also return -1 if there is an invalid dice roll (>6 or <1)

Rule for busted, is that does not fit any scoring pattern in:   
https://kingdom-come-deliverance.fandom.com/wiki/Dice/KCD2#Scoring
*/
int is_busted(int dices[], int number_of_dices) {

	// first check if it contains any 1 or 5
	for (int i=0; i<number_of_dices; i++) {
		if (dices[i] == 1 || dices[i] == 5) {
			return 0;
		} 
	}

	// After, there is no 1 or 5 present.
	// Only possible ways are repeated dice of >=3.

	if (number_of_dices >= 3) {
		int count_table[6] = {0};

		// count the number of occurance for each dice
		for (int i=0; i<number_of_dices; i++) {
			const int roll = dices[i];
			if (roll > 6 || roll < 1) return -1;
			count_table[roll-1]++;
		}

		// see if any exceeds 3.
		for (int c=0; c<6; c++) {
			if (count_table[c] >= 3) {
				return 0;
			}
		}
	}

	return 1;
}

/*
Internal function for recursively match patterns until there are no more.

* Modifies count_table
*/
int match_all_score_pattern(int* count_table) {

	/*
	Filter approach, the higher one contains the lower one.
	- six in a row
	- five in a row
	- triplets or more
	- individual score
	*/
	
	// SIX IN A ROW
	if (
		count_table[0] == 1
		&& count_table[1] == 1
		&& count_table[2] == 1
		&& count_table[3] == 1
		&& count_table[4] == 1
		&& count_table[5] == 1
	) {
		for (int j=0; j<6; j++) count_table[j]--; // uncount 
		return 1500;
	}

	// FIVE IN A ROW!
	if (
		count_table[1] >= 1
		&& count_table[2] >= 1
		&& count_table[3] >= 1
		&& count_table[4] >= 1
	) {

		// 2,3,4,5,6
		if (count_table[5] >= 1) {
			// remove the counted dice
			for (int j=1; j<6; j++) count_table[j]--;

			return 750 + match_all_score_pattern(count_table);
		}; 
		// 1,2,3,4,5
		if (count_table[0] >= 1) {

			// remove the counted dice
			for (int j=0; j<5; j++) count_table[j]--;

			return 500 + match_all_score_pattern(count_table);
		};
	}

	// Triplets and beyond
	for (int i=0; i<6; i++) {
		if (count_table[i] >= 3) {
			
			int triplet_score = 0;
			switch (i) {
				case 0: triplet_score = 1000; break;
				case 1: triplet_score = 200; break;
				case 2: triplet_score = 300; break;
				case 3: triplet_score = 400; break;
				case 4: triplet_score = 500; break;
				case 5: triplet_score = 600; break;
				default: triplet_score = 0; break;
			}

			// Doubling for additional kinds after 3
			for (int p=3; p < count_table[i]; p++) {
				triplet_score *= 2;
			}
			count_table[i] = 0; // don't count them again

			return triplet_score + match_all_score_pattern(count_table);
		}
	}

	// Indiviual 1s & 5s leftover.
	int one_or_five_scores = 0;
	if (count_table[0] >= 1) {
		one_or_five_scores += count_table[0] * 100;
		count_table[0] = 0;
	}
	if (count_table[4] >= 1) {
		one_or_five_scores += count_table[4] * 50;
		count_table[4] = 0;
	}

	return one_or_five_scores;
}

/*
Compute score based on the rules:
https://kingdom-come-deliverance.fandom.com/wiki/Dice/KCD2#Scoring

Return points
- still returns 0 if there is left over
- returns -1 if there is invalid dices (>6 dices)
*/
int compute_score(int dices[], int number_of_dices) {

	if (number_of_dices > 6 || number_of_dices < 1) {
		return -1;
	}

	// count the number of occurance of each face
	int count_table[6] = {0};
	for (int i=0; i<number_of_dices; i++) {
		const int roll = dices[i];
		if (roll > 6 || roll < 1) return -1;
		count_table[roll-1]++;
	}

	int final_score = match_all_score_pattern(count_table);

	// Check for left overs
	for (int i=0; i<6; i++) {
		if (count_table[i] > 0) {
			return 0;
		}
	}
	return final_score; 
}
