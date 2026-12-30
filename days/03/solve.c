#include "aoc.h"
#include <stdio.h>
#include <string.h>

char get_char(char *input, int dim, int row, int column);

void part1(char *input, char out[static 64])
{
	char *ptr = strchr(input, '\n');
	int dim = (ptr - input);

	int squares = 0;
	for (int r = 0; r < dim - 1; r++) {
		for (int c = 0; c < dim - 1; c++) {
			char ul = get_char(input, dim, r, c);
			if (ul != '#')
				continue;

			char ur = ' ';
			char ll = ' ';
			char lr = ' ';
			for (int d = 1;; d++) {
				if (!ur || !ll || !lr)
					break;

				ur = get_char(input, dim, r, c + d);
				if (ur != '#')
					continue;
				ll = get_char(input, dim, r + d, c);
				if (ll != '#')
					continue;
				lr = get_char(input, dim, r + d, c + d);

				if (lr == '#')
					squares++;
			}
		}
	}
	sprintf(out, "%d", squares);
}

void part2(char *input, char out[static 64])
{
	char *ptr = strchr(input, '\n');
	int dim = (ptr - input);

	int squares = 0;
	for (int r = 0; r < dim - 1; r++) {
		for (int c = 0; c < dim - 1; c++) {
			char ul = get_char(input, dim, r, c);
			if (ul != '#')
				continue;

			char ur, ll, lr;
			for (int d = 1; d < dim; d++) {
				for (int skew = 0; skew < d; skew++) {
					ur = get_char(input, dim, r + skew, c + (d - skew));
					if (ur != '#')
						continue;
					ll = get_char(input, dim, r + (d - skew), c - skew);
					if (ll != '#')
						continue;
					lr = get_char(input, dim, r + d, c + d - (2 * skew));

					if (lr == '#')
						squares++;
				}
			}
		}
	}
	sprintf(out, "%d", squares);
}

char get_char(char *input, int dim, int row, int column)
{
	if (dim < 0 || row < 0 || column < 0 || row >= dim || column >= dim)
		return '\0';

	return input[(row * (dim + 1)) + column];
}