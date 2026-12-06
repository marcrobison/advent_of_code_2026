#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

size_t num_lines(FILE *f) {
	fseek(f, 0L, SEEK_SET); // go to start of file
	size_t l_count = 0;
	int c;
	while ((c = fgetc(f)) != EOF) {
		if (c == '\n')
			l_count++;
	}
	fseek(f, 0L, SEEK_SET); // go to start of file
	return l_count;
}

long int get_filesize(FILE *f) {
	long int ret;
	ret = fseek(f, 0, SEEK_END);
	if (ret == -1)
		return -1;
	ret = ftell(f);
	rewind(f);
	return ret;
}

void fill_array_from_file(FILE *f, char *arr, size_t arr_size,
			  bool skip_newlines) {
	rewind(f);
	size_t idx = 0;
	int c;
	while ((c = fgetc(f)) != EOF && idx + 1 < arr_size) {
		if (skip_newlines && c == '\n')
			continue;
		arr[idx++] = c;
	}
	arr[idx] = '\0';
}

char *read_file(char *path, bool skip_newlines) {
	FILE *f = fopen(path, "r");
	if (f == NULL) {
		perror(path);
		return NULL;
	}

	long int size = get_filesize(f);
	if (size == -1)
		return NULL;
	char *contents = malloc(size);
	if (contents == NULL)
		return NULL;
	fill_array_from_file(f, contents, size, skip_newlines);
	fclose(f);
	return contents;
}
