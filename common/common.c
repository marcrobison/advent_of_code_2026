#include <stdio.h>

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
