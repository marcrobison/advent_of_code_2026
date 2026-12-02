#include "common.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *sequence = "roygbv";

int get_distance(char next_waypoint, size_t *field_idx) {
	int distance_traveled = 0;
	char c = sequence[*field_idx % strlen(sequence)];
	if (c == next_waypoint) {
		(*field_idx)++;
		distance_traveled++;
		c = sequence[*field_idx % strlen(sequence)];
	}
	while (c != next_waypoint) {
		(*field_idx)++;
		distance_traveled++;
		c = sequence[*field_idx % strlen(sequence)];
	}
	return distance_traveled;
}

size_t get_prog_len(FILE *f) {
	int c;
	size_t len = 1;
	while ((c = fgetc(f)) != EOF) {
		if (c != '\n')
			len++;
	}
	fseek(f, 0L, SEEK_SET);
	return len;
}

int main(void) {
	char const *fname = "inputs/input";
	FILE *f = fopen(fname, "r");
	if (f == NULL) {
		perror(fname);
		return EXIT_FAILURE;
	}
	char prog[get_prog_len(f) + 1U] = {}; // allocate space for terminator
	fgets(prog, sizeof(prog) - 1, f);
	size_t field_idx = 0;
	int total_distance = 0;
	for (size_t i = 0; i < strlen(prog); i++)
		total_distance += get_distance(prog[i], &field_idx);
	printf("total distance: %d\n", total_distance);

	return EXIT_SUCCESS;
};
