#include "common.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int solutions_examples[] = {1, 1, 1, 1, 2, 2, 2, 2, 5, 30};

int main(void) {
	char const *fname = "inputs/example_input";
	FILE *f = fopen(fname, "r");
	if (f == NULL) {
		perror(fname);
		return EXIT_FAILURE;
	}

	return EXIT_SUCCESS;
};
