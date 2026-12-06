#include "common.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Smallest total number of instructions?

int get_barcode_len(char *line) {
	int len = 0;
	while (*(line++) != '\n') {
		len++;
	}
	return len;
}

bool test_code_size(char *line, int len, int w_len) {
	int idx = 0;
	char window[w_len] = {};
	while (idx < len) {
		char new_char = line[idx];
		char *current_char = &window[idx % w_len];
		// printf("testing: %c | idx: %d | w_len: %d\n", new_char, idx,
		//       w_len);
		idx++;
		if (new_char == '?')
			continue;
		else if (*current_char == 0) {
			*current_char = new_char;
		} else if (new_char != *current_char) {
			return false;
		}
	}
	return true;
}

int main(int argc, char **argv) {
	char *fname = argc > 1 ? argv[1] : "input";
	FILE *f = fopen(fname, "r");
	if (f == NULL) {
		perror(fname);
		return EXIT_FAILURE;
	}
	char line[100];
	char *ret = line;
	size_t total = 0;
	while ((ret = fgets(line, sizeof(line), f)) != NULL) {
#ifdef LOG
		printf("%s", line);
#endif
		int len = get_barcode_len(line);
		for (int window_len = 1; window_len <= len; window_len++) {
			char window[window_len];
			if (test_code_size(line, len, window_len) == true) {
#ifdef LOG
				printf("window size %d works!\n", window_len);
#endif
				total += window_len;
				break;
			}

#ifdef LOG
			else {
				printf("window size %d doesn't work\n",
				       window_len);
			}
#endif
		}
	}
	printf("%zu\n", total);
	fclose(f);

	return EXIT_SUCCESS;
}
