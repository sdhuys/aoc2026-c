#include "aoc.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INSTR 16
#define P2_SCREEN_MAX 9999
#define P1_MAX_RESULTS (MAX_INSTR * (MAX_INSTR + 1) * (MAX_INSTR + 1))

struct instruction {
	int (*f)(int n, int a, int b);
	int a;
	int b;
};

static int append(int n, int a, int b)
{
	(void)b;
	int shift = 10;
	while (shift <= a)
		shift *= 10;
	return n * shift + a;
}

static int multiply(int n, int a, int b)
{
	(void)b;
	return n * a;
}

static int divide(int n, int a, int b)
{
	(void)b;
	return a ? n / a : n;
}

static int backspace(int n, int a, int b)
{
	(void)a;
	(void)b;
	return n / 10;
}

static int replace(int n, int a, int b)
{
	int out = n, place = 1;
	do {
		if (n % 10 == a)
			out += (b - a) * place;
		n /= 10;
		place *= 10;
	} while (n);
	return out;
}

static int to_octal(int n, int a, int b)
{
	(void)a;
	(void)b;
	int out = 0;
	for (int place = 1; n; n /= 8, place *= 10)
		out += (n % 8) * place;
	return out;
}

static int parse_instructions(const char *input, struct instruction instr[MAX_INSTR])
{
	int count = 0;
	const char *p = input;

	while ((p = strchr(p, '[')) != NULL) {
		const char *end = strchr(p, ']');
		char cmd[32];

		if (!end || count >= MAX_INSTR || end - p - 1 >= (int)sizeof(cmd))
			return -1;

		size_t len = (size_t)(end - p - 1);
		memcpy(cmd, p + 1, len);
		cmd[len] = '\0';

		struct instruction *in = &instr[count++];
		char *arrow = strstr(cmd, "->");

		if (strcmp(cmd, "oct") == 0) {
			in->f = to_octal;
		} else if (strcmp(cmd, "bksp") == 0) {
			in->f = backspace;
		} else if (*cmd == '*') {
			in->f = multiply;
			in->a = atoi(cmd + 1);
		} else if (*cmd == '/') {
			in->f = divide;
			in->a = atoi(cmd + 1);
		} else if (arrow) {
			in->f = replace;
			in->a = atoi(cmd);
			in->b = atoi(arrow + 2);
		} else {
			in->f = append;
			in->a = atoi(cmd);
		}

		p = end + 1;
	}

	return count;
}

static int compare_int(const void *x, const void *y)
{
	int a = *(const int *)x;
	int b = *(const int *)y;
	return (a > b) - (a < b);
}

void part1(char *input, char out[static 64])
{
	struct instruction instr[MAX_INSTR] = {0};
	int c = parse_instructions(input, instr);

	int results[P1_MAX_RESULTS];
	size_t count = 0;

	// j == c and k == c mean NO BUTTON PRESS
	for (int i = 0; i < c; i++) {
		int first = instr[i].f(0, instr[i].a, instr[i].b);

		for (int j = 0; j <= c; j++) {
			int second = j < c ? instr[j].f(first, instr[j].a, instr[j].b) : first;

			for (int k = 0; k <= c; k++) {
				results[count++] = k < c
						       ? instr[k].f(second, instr[k].a, instr[k].b)
						       : second;
			}
		}
	}

	qsort(results, count, sizeof(results[0]), compare_int);

	int total = 0;
	for (size_t i = 0; i < count; i++) {
		if (i == 0 || results[i] != results[i - 1])
			total += results[i];
	}

	snprintf(out, 64, "%d", total);
}

void part2(char *input, char out[static 64])
{
	struct instruction instr[MAX_INSTR] = {0};
	int c = parse_instructions(input, instr);

	bool seen[P2_SCREEN_MAX + 1] = {false};
	int stack[P2_SCREEN_MAX + 1];
	int top = 0;
	int sum = 0;
	seen[0] = true;
	stack[top++] = 0;

	while (top) {
		int n = stack[--top];

		for (int i = 0; i < c; i++) {
			int r = instr[i].f(n, instr[i].a, instr[i].b);

			if (r < 0 || r > P2_SCREEN_MAX || seen[r])
				continue;

			seen[r] = true;
			sum += r;
			stack[top++] = (int)r;
		}
	}

	snprintf(out, 64, "%d", sum);
}