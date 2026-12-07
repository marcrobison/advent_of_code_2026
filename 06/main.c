#include "common.h"
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// we define a side of the grid as the smallest list of connections to a non
// identical vertex

// we can then find the certerpoint of a side by finding the node with a
// distrance of exactly floor(len(side)/2) to both verteces
// we do this again for the second certerpoint

// after that we look for a that is linked to those two with that same distance

// Node datastructure:
// - Linked list representation? Not very efficient for traversing
// (non-contiguous memory)
// - Looking into graphs should point the best way forward.
// From what I understand what we have is an "adjacency list".
// Going forward I should just pick a somewhat efficient implementation for it.

bool is_vertex() { return true; }
bool is_side() { return true; }

int main(int argc, char **argv) {
	char *fname = argc > 1 ? argv[1] : "input";

	return EXIT_SUCCESS;
}
