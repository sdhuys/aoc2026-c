#include "aoc.h"
#include "htable.h"
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void update_tops(long *keys, int *vals, long key, int val, int top_count);
void update_mins(long *keys, int *vals, long key, int val, int min_count);

void part1(char *input, char out[static 64])
{
	struct htable *h = htable_create(0x800, sizeof(long), sizeof(int), NULL, NULL);
	if (!h)
		return;

	long top_keys[3] = {0};
	int top_vals[3] = {0};

	char *end;
	for (char *p = input;; p = end) {
		long key = strtol(p, &end, 10);
		if (end == p)
			break;

		int val = 1;
		int *count = htable_get(h, &key);
		if (count)
			val = ++(*count);
		else
			htable_insert(h, &key, &val);

		update_tops(top_keys, top_vals, key, val, 3);
	}

	sprintf(out, "%ld", top_keys[0] * top_keys[1] * top_keys[2]);
	htable_destroy(h);
}
void part2(char *input, char out[static 64])
{
	struct htable *h = htable_create(0x800, sizeof(long), sizeof(int), NULL, NULL);
	if (!h)
		return;

	char *end;
	for (char *p = input;; p = end) {
		long key = strtol(p, &end, 10);
		if (end == p)
			break;

		int *count = (int *)htable_get(h, &key);
		if (count)
			++(*count);
		else {
			int one = 1;
			htable_insert(h, &key, &one);
		}
	}

	long min_keys[3] = {0};
	int min_vals[3] = {INT_MAX, INT_MAX, INT_MAX};

	for (size_t i = 0; i < h->capacity; i++) {
		if (h->states[i] != HTBL_OCCUPIED)
			continue;
		long key = *((long *)(h->keys + i * sizeof(long)));
		int value = *((int *)(h->values + i * sizeof(int)));
		update_mins(min_keys, min_vals, key, value, 3);
	}

	long r = min_keys[0] * min_keys[1] * min_keys[2];
	sprintf(out, "%ld", r);
	htable_destroy(h);
}

void update_tops(long *keys, int *vals, long key, int val, int top_count)
{
	int i = 0;
	while (i < top_count - 1 && keys[i] != key)
		i++;

	if (keys[i] != key && val <= vals[i])
		return;

	int j = i;
	while (j > 0 && vals[j - 1] < val)
		j--;

	keys[i] = keys[j];
	vals[i] = vals[j];
	keys[j] = key;
	vals[j] = val;
}

void update_mins(long *keys, int *vals, long key, int val, int min_count)
{
	int i = min_count - 1;
	if (val >= vals[i])
		return;

	while (i > 0 && vals[i - 1] > val)
		i--;

	memmove(&vals[i + 1], &vals[i], sizeof(val) * (min_count - i - 1));
	memmove(&keys[i + 1], &keys[i], sizeof(key) * (min_count - i - 1));
	vals[i] = val;
	keys[i] = key;
}
