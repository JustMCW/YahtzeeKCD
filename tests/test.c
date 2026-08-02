#include "../src/game.h"

#include <stdio.h>

static int failures = 0; // static here means exist through out the program.

#define EXPECT_EQ(expected, actual)                                            \
	do {                                                                       \
		int e = (expected);                                                    \
		int a = (actual);                                                      \
		if (e != a) {                                                          \
			fprintf(stderr, "%s:%d: expected %d, got %d\n", __FILE__,          \
			        __LINE__, e, a);                                           \
			failures++;                                                        \
		}                                                                      \
	} while (0)

#define _ARRAY(...) __VA_ARGS__
#define test_macro(func, input1, e_output)                                     \
	do {                                                                       \
		int t_data[] = input1;                                                 \
		int N_dice = sizeof(t_data) / sizeof(t_data[0]);                       \
		EXPECT_EQ(e_output, func(t_data, N_dice));                             \
	} while (0)


void test_is_busted() {

	test_macro(is_busted, _ARRAY({5, 6, 2, 3}), 0);
	test_macro(is_busted, _ARRAY({1}), 0);
	test_macro(is_busted, _ARRAY({3}), 1);

	test_macro(is_busted, _ARRAY({1, 2, 3, 4, 5, 6}), 0);
	test_macro(is_busted, _ARRAY({1, 2, 3, 4, 5}), 0);
	test_macro(is_busted, _ARRAY({ 2, 3, 4, 5, 6}), 0);
	test_macro(is_busted, _ARRAY({ 2, 3, 4, 5}), 0);
	test_macro(is_busted, _ARRAY({ 2, 3, 4,6,6}), 1);
	test_macro(is_busted, _ARRAY({ 2, 3, 4,6,6, 6}), 0);

	test_macro(is_busted, _ARRAY({1, 2, 3, 4, 5, 6}), 0);
	test_macro(is_busted, _ARRAY({3, 3, 4, 4, 6, 6}), 1);
	test_macro(is_busted, _ARRAY({3, 3, 3}), 0);
	test_macro(is_busted, _ARRAY({1, 3, 3}), 0);
	test_macro(is_busted, _ARRAY({6, 6, 6, 6}), 0);
	test_macro(is_busted, _ARRAY({2, 2, 3, 4, 4}), 1);
	test_macro(is_busted, _ARRAY({6, 2, 3, 4, 5}), 0);
	test_macro(is_busted, _ARRAY({6, 1, 2, 3, 4, 5}), 0);

    // Weird mf cases
	test_macro(is_busted, _ARRAY({7, 7}), 1);        
	test_macro(is_busted, _ARRAY({-1, -2}), 1); 
	test_macro(is_busted, _ARRAY({-1, -2, -3}), -1);
	test_macro(is_busted, _ARRAY({7, 7, 7}), -1);
}

void test_compute_points() {

	// Individual
	test_macro(compute_score, _ARRAY({5}), 50);
	test_macro(compute_score, _ARRAY({1}), 100);
	test_macro(compute_score, _ARRAY({3}), 0);
	test_macro(compute_score, _ARRAY({3,3}), 0);
	test_macro(compute_score, _ARRAY({1,1}), 200);

	// In a row
	test_macro(compute_score, _ARRAY({1, 2, 3, 4, 5, 6}), 1500);
	test_macro(compute_score, _ARRAY({1, 2, 3, 4, 5}), 500);
	test_macro(compute_score, _ARRAY({6, 2, 3, 4, 5}), 750);

	test_macro(compute_score, _ARRAY({5, 2, 3, 4, 5, 1}), 550);

	// Triplets and doubles
	test_macro(compute_score, _ARRAY({2,2,2}), 200);
	test_macro(compute_score, _ARRAY({2,2,2, 2}), 400);
	test_macro(compute_score, _ARRAY({2,2,2, 2, 2}), 800);
	test_macro(compute_score, _ARRAY({2,2, 2,2, 2, 2}), 1600);

	test_macro(compute_score, _ARRAY({4,4,4,4}), 800);
	test_macro(compute_score, _ARRAY({1,1}), 200);
	test_macro(compute_score, _ARRAY({1,1, 1}), 1000);
	test_macro(compute_score, _ARRAY({5,5, 5}), 500);
	test_macro(compute_score, _ARRAY({1, 1,1, 1}), 2000);

	// Mix triplets + individual
	test_macro(compute_score, _ARRAY({1, 1,1, 3, 3, 3}), 1300);
	test_macro(compute_score, _ARRAY({2,2,2,2, 1, 1}), 600);
	test_macro(compute_score, _ARRAY({1,2,3,4,5, 1}), 600);

	// Unused left over is invalid.
	test_macro(compute_score, _ARRAY({6,6,6,6, 2}), 0);
	test_macro(compute_score, _ARRAY({5, 2, 3, 4, 5, 5}), 0); // left over 2, 3 ,4

	// Questionable rolls
	test_macro(compute_score, _ARRAY({1,1,1,1,1,1,1,1,1,1,1,1,1}), -1);
	test_macro(compute_score, _ARRAY({1,1,1,1,1,1,1,1,1,1,1,1,1}), -1);
	test_macro(compute_score, _ARRAY({2,3,4,5,6,7}), -1);
	test_macro(compute_score, _ARRAY({888,1}), -1);
}

int main(void) {

	test_is_busted();
	test_compute_points();

	if (failures == 0) {
		puts("All tests passed!");
		return 0;
	}

	printf("%d test(s) failed.\n", failures);
	return 1;
}