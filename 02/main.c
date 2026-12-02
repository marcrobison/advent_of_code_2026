#include "common.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *sequence = "roygbv";

int distance(char next_waypoint, size_t *field_idx) {
	int distance_traveled = 0;
	char c = sequence[*field_idx % strlen(sequence)];
	while (c != next_waypoint) {
		distance_traveled++;
	}
	*field_idx += distance_traveled;
	return distance_traveled;
}

int main(void) {
	char const *fname = "inputs/example_input";
	FILE *f = fopen(fname, "r");
	if (f == NULL) {
		perror(fname);
		return EXIT_FAILURE;
	}
	int index = 5;

	return EXIT_SUCCESS;
}
