#include "aoc.h"
#include <stdio.h>
#include <string.h>

void part1(char *input, char out[static 64])
{
	static const char colors[] = "roygbv";
	int pos = 0; // start on red
	int steps = 0;

	for (; *input; input++) {
		const char *p = strchr(colors, *input);
		if (!p)
			continue;

		int next = p - colors;
		steps += (next - pos + 5) % 6 + 1; // 1..6
		pos = next;
	}
	sprintf(out, "%d", steps);
}
void part2(char *input, char out[static 64])
{
	static const char colors[] = "roygbv";
	int counts[6] = {0};

	for (; *input; input++) {
		const char *p = strchr(colors, *input);
		if (!p)
			continue;
		counts[p - colors]++;
	}
	int total = 0;
	int pos = 0;
	for (int c = 0; c < 6; c++) {
		total += 6 * counts[pos];
		counts[pos] = 0;
		int nxt = pos;
		do {
			nxt = (nxt + 5) % 6;
			if (nxt == 0)
				break;
		} while (counts[nxt] == 0);

		total += (nxt - pos + 5) % 6 + 1;
		counts[nxt]--;
		pos = nxt;
	}

	sprintf(out, "%d", total);
}
