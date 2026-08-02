#ifndef GAME_H // remember this guys are here so taht you can do #include
#define GAME_H // more than once throughout your project.


int roll_dice();
int *roll_n_dices(int n);
int is_busted(int dices[], int number_of_dices);
int compute_score(int dices[], int number_of_dices);

#endif
