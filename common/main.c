#include "aoc.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static char *slurp(const char *path)
{
	FILE *f = fopen(path, "rb");
	if (!f) {
		perror(path);
		exit(1);
	}
	fseek(f, 0, SEEK_END);
	long n = ftell(f);
	rewind(f);
	char *s = calloc((size_t)n + 1, 1);
	if (!s || fread(s, 1, (size_t)n, f) != (size_t)n)
		exit(1);
	fclose(f);
	return s;
}

int main(int argc, char **argv)
{
	if (argc != 2)
		return 2;
	void (*parts[])(char *, char *) = {part1, part2};
	for (int i = 0; i < 2; i++) {
		char *input = slurp(argv[1]);
		char out[64] = {'-'};
		clock_t t = clock();
		parts[i](input, out);
		fprintf(
		    stderr, "part %d: %.3f ms\n", i + 1, 1000.0 * (clock() - t) / CLOCKS_PER_SEC);
		puts(out);
		free(input);
	}
}
