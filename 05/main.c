#include "common.h"
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

size_t append_9(size_t in) { return in * 10 + 9; }
size_t mul_9(size_t in) { return in * 9; }

size_t div_2_rounded(size_t in) { return in / 2; }
size_t mul_8(size_t in) { return in * 8; }
size_t append_3(size_t in) { return in * 10 + 3; }
size_t decimal_to_base(size_t in, int base) {
	size_t rslt = 0, digitPos = 1;
	while (in) {
		rslt += (in % base) * digitPos;
		in /= base;
		digitPos *= 10;
	}
	return rslt;
}
size_t oct(size_t in) { return decimal_to_base(in, 8); }
size_t digit_to_digit(size_t in, uint old, uint new) {
	size_t rslt = 0, digitPos = 1;
	if (in == 0)
		return new;
	while (in != 0) {
		size_t digit = (in % 10);
		in /= 10;
		if (digit == old) {
			digit = new;
		}
		rslt += digit * digitPos;
		digitPos *= 10;
	}
	return rslt;
}
size_t one_to_nine(size_t in) { return digit_to_digit(in, 1U, 9U); }
size_t append_4(size_t in) { return in * 10 + 4; }
size_t backspace(size_t in) { return in / 10; }
size_t zero_to_nine(size_t in) { return digit_to_digit(in, 0U, 9U); }
size_t mul_6(size_t in) { return in * 6; }

typedef size_t (*button)(size_t);
#ifdef TESTS
button buttons[] = {append_9,	 mul_9, div_2_rounded,
		    one_to_nine, oct,	backspace};
#endif
#ifndef TESTS
button buttons[] = {div_2_rounded, mul_8,     append_3,	    oct,  one_to_nine,
		    append_4,	   backspace, zero_to_nine, mul_6};
#endif

int main(int argc, char **argv) {
	char *fname = argc > 1 ? argv[1] : "input";
	int const num_presses = 3;
	int num_buttons = (sizeof(buttons) / sizeof(button));
	size_t results[(int)pow(num_buttons, num_presses)] = {};
	bool is_present[10000] = {false};
	size_t sum = 0;

	int count = 0;
	for (int k = 0; k < num_buttons; k++) {
		for (int j = 0; j < num_buttons; j++) {
			for (int i = 0; i < num_buttons; i++) {
				results[count] = buttons[i](results[count]);
				results[count] = buttons[j](results[count]);
				results[count] = buttons[k](results[count]);
#ifdef LOG
				printf("k=%d j=%d i=%d %zu\n", k, j, i,
				       results[count]);
#endif
				count++;
			}
		}
	}
	for (int i = 0; i < sizeof(results) / sizeof(results[0]); i++) {
		is_present[results[i]] = true;
	}
	for (int i = 0; i < sizeof(is_present) / sizeof(is_present[0]); i++) {
		if (is_present[i] == true) {

#ifdef SHOW_NUM_PRESENT
			printf("%d\n", i);
#endif
			sum += i;
		}
	}
	printf("%zu", sum);

	return EXIT_SUCCESS;
}
