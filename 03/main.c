#include "common.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// find a first '#' character
// - choose direction (let's say right)
// - count the number of characters before reaching a '#' if there is one
// if there is none, stop.
// - try remaining sides (left right and down)
// - start again until reaching the end of the line
// since we start left to right and up to down I'm assuming we will catch
// everything.

struct Map {
	size_t width, height;
	char *cells;
};

// assumes map is uniform
void get_map_dimensions(FILE *f, size_t *w, size_t *h) {
	*w = 0, *h = 0;
	rewind(f);
	int c;
	bool is_first_line = true;
	while ((c = fgetc(f)) != EOF) {
		if (c == '\n') {
			is_first_line = false;
			(*h)++;
		} else if (is_first_line) {
			(*w)++;
		}
	}
}

int load_map_from_file(char *filename, struct Map *out) {
	FILE *f = fopen(filename, "r");
	if (f == NULL) {
		return -1;
	}
	size_t width, height;
	get_map_dimensions(f, &width, &height);

	size_t size = width * height + 1;
	char *cells = malloc(size);
	if (cells == NULL) {
		return -1;
	}
	*out = (struct Map){.width = width, .height = height, .cells = cells};
	fill_array_from_file(f, out->cells, size, true);
	return 0;
}

size_t get_idx(size_t map_width, size_t x, size_t y) {
	return map_width * y + x;
}

size_t get_x(size_t width, size_t idx) { return idx % width; }
size_t get_y(size_t width, size_t idx) { return idx / width; }

bool is_pound(struct Map const *m, size_t x, size_t y) {
	if (x > m->width || y > m->height)
		return false;
	else if (m->cells[get_idx(m->width, x, y)] == '#')
		return true;
	return false;
}

bool is_square(struct Map const *m, size_t x, size_t y, size_t distance) {
	if (is_pound(m, x, y) && is_pound(m, x + distance, y) &&
	    is_pound(m, x, y + distance) &&
	    is_pound(m, x + distance, y + distance))
		return true;
	return false;
}

int main(int argc, char **argv) {
	char *fname = argc > 1 ? argv[1] : "input";
	struct Map m;
	int err = load_map_from_file(fname, &m);
	if (err != 0) {
		perror("failed to load map from file");
		return EXIT_FAILURE;
	}
	// printf("width: %zu\nheight: %zu\n", m.width, m.height);

	size_t square_count = 0;
	size_t idx = 0;
	while (m.cells[idx] != '\0') {
		//  move to a '#' square
		// find a second '#' on that same line
		size_t distance = 1;
		size_t x2, y2;
		x2 = get_x(m.width, idx + distance),
		y2 = get_y(m.width, idx + distance);
		while (y2 == get_y(m.width, idx)) {
			//		printf("\np1(%zu,%zu) ", get_x(m.width,
			// idx), 		       get_y(m.width, idx));
			// printf("p2(%zu,%zu) ", x2, y2);
			// test against that 2nd '#'
			if (is_square(&m, get_x(m.width, idx),
				      get_y(m.width, idx), distance)) {
				//			printf("is square!");
				square_count++;
			}
			distance++;
			x2 = get_x(m.width, idx + distance),
			y2 = get_y(m.width, idx + distance);
		};
		idx++;
	}

	printf("\nnum squares: %zu\n", square_count);

	free(m.cells);
	return EXIT_SUCCESS;
}
