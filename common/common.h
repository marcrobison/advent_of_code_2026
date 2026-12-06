#pragma once

#include <stdbool.h>
#include <stdio.h>
size_t num_lines(FILE *f);
long int get_filesize(FILE *f);
char *read_file(char *path, bool skip_newlines);
void fill_array_from_file(FILE *f, char *arr, size_t arr_size,
			  bool skip_newlines);
