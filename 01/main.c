#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_ID 1000

size_t num_lines(FILE *f) {
	fseek(f, 0L, SEEK_SET); // go to start of file
	size_t l_count = 0;
	char c;
	while ((c = fgetc(f)) != EOF) {
		if (c == '\n')
			l_count++;
	}
	fseek(f, 0L, SEEK_SET); // go to start of file
	return l_count;
}

int line_to_ID(char *line) { return atoi(line); }

void fill_count_array(FILE *f, int *count_per_crate, size_t num_crates) {
	for (size_t i = 0; i < num_crates; i++) {
		char line[10];
		fgets(line, sizeof(line), f);
		int id = line_to_ID(line);
		count_per_crate[id]++;
	}
}

int get_max_id(int const *count_per_crates, size_t num_crates) {
	int max = count_per_crates[0];
	int max_idx = 0;
	for (size_t i = 0; i < num_crates; i++) {
		if (count_per_crates[i] > max) {
			max = count_per_crates[i];
			max_idx = i;
		}
	}
	return max_idx;
}

int find_max_product(FILE *f, size_t n_crates) {
	int count_per_crate[MAX_ID] = {};
	fill_count_array(f, count_per_crate, n_crates);

	int maxes[3];
	for (int i = 0; i < 3; i++) {
		maxes[i] = get_max_id(count_per_crate, MAX_ID);
		count_per_crate[maxes[i]] = -1;
		printf("max n°%d: %d\n", i + 1, maxes[i]);
	}
	return maxes[0] * maxes[1] * maxes[2];
}

int main(void) {
	FILE *f = fopen("inputs/input", "r");
	size_t n_crates = num_lines(f);
	int max_prod = find_max_product(f, n_crates);
	printf("flag: %d\n", max_prod);

	return EXIT_SUCCESS;
}
