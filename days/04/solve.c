#include "aoc.h"

static bool fits(const char *s, size_t n, int period)
{
	char pattern[period];
	memset(pattern, '?', period);
	int period_index = 0;

	for (size_t i = 0; i < n; i++) {
		char c = s[i];
		if (c == '\0')
			return true;

		if (c == '\n')
			continue;

		if (++period_index == period)
			period_index = 0;

		if (c == '?')
			continue;
		if (pattern[period_index] != '?' && pattern[period_index] != c)
			return false;
		pattern[period_index] = c;
	}
	return true;
}

void part1(char *input, char out[static 64])
{
	int r = 0;

	while (*input) {
		int len = strchr(input, '\n') - input;
		int period;
		for (period = 1; period < len; period++) {
			if (fits(input, len, period))
				break;
		}
		r += period;
		input += len + 1; // +1 for newline
	}
	sprintf(out, "%d", r);
}

void part2(char *input, char out[static 64])
{
	int period = 1;
	while (!fits(input, __INT_MAX__, period))
		period++;
	snprintf(out, 64, "%d", period);
}