#include "htable.h"
#include <stdbit.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct htable *htable_create(size_t capacity,
			     size_t key_size,
			     size_t value_size,
			     size_t (*hash)(const void *key),
			     bool (*is_equal)(const void *a, const void *b))
{
	if (!stdc_has_single_bit(capacity) || !key_size || !value_size || (!hash != !is_equal))
		return NULL;

	struct htable *htbl = malloc(sizeof(*htbl));
	if (!htbl)
		return NULL;

	htbl->capacity = capacity;
	htbl->keys = calloc(capacity, key_size);
	if (!htbl->keys)
		goto keys_fail;
	htbl->values = calloc(capacity, value_size);
	if (!htbl->values)
		goto values_fail;
	htbl->states = calloc(capacity, sizeof(table_entry_state));
	if (!htbl->states)
		goto states_fail;
	htbl->hash = hash;
	htbl->is_equal = is_equal;
	htbl->occupancy = 0;
	htbl->key_size = key_size;
	htbl->value_size = value_size;

	return htbl;

states_fail:
	free(htbl->values);
values_fail:
	free(htbl->keys);
keys_fail:
	free(htbl);
	return NULL;
}

/* FNV-1a */
static size_t hash_bytes(const void *key, size_t size)
{
	const unsigned char *p = key;
	uint64_t h = 14695981039346656037u;

	for (size_t i = 0; i < size; i++) {
		h ^= p[i];
		h *= 1099511628211u;
	}
	return (size_t)h;
}

static size_t key_hash(const struct htable *h, const void *key)
{
	size_t hash = h->hash ? h->hash(key) : hash_bytes(key, h->key_size);
	return hash & (h->capacity - 1);
}

static bool keys_equal(const struct htable *h, const void *a, const void *b)
{
	return h->is_equal ? h->is_equal(a, b) : memcmp(a, b, h->key_size) == 0;
}

static void *key_ptr(const struct htable *h, size_t i)
{
	return (char *)h->keys + i * h->key_size;
}

static void *value_ptr(const struct htable *h, size_t i)
{
	return (char *)h->values + i * h->value_size;
}

void htable_destroy(struct htable *htable)
{
	free(htable->keys);
	free(htable->values);
	free(htable->states);
	free(htable);
}

static inline size_t probe_triangular(size_t hash, size_t i, size_t capacity)
{
	return (hash + ((i * (i + 1)) / 2)) & (capacity - 1);
}

// if key in dictionary: return true and its index in out_i
// else: return false and out_i is insert position (out_i == capacity means FULL)
bool htable_query(struct htable *h, const void *key, size_t *out_i)
{
	size_t hash = key_hash(h, key);
	size_t first_deleted_i = h->capacity;

	for (size_t i = 0; i < h->capacity; i++) {
		*out_i = probe_triangular(hash, i, h->capacity);
		if (h->states[*out_i] == HTBL_OCCUPIED && keys_equal(h, key_ptr(h, *out_i), key))
			return true;
		if (h->states[*out_i] == HTBL_EMPTY) {
			*out_i = first_deleted_i == h->capacity ? *out_i : first_deleted_i;
			return false;
		}
		if (h->states[*out_i] == HTBL_DELETED && first_deleted_i == h->capacity)
			first_deleted_i = *out_i;
	}
	*out_i = first_deleted_i;

	return false;
}

void *htable_get(struct htable *h, const void(*key))
{
	size_t idx;
	bool found = htable_query(h, key, &idx);
	if (!found)
		return NULL;

	return value_ptr(h, idx);
}

bool htable_insert(struct htable *h, const void *key, const void *value)
{
	size_t idx;
	bool key_already_present = htable_query(h, key, &idx);

	if (idx == h->capacity)
		return false;

	if (!key_already_present) {
		h->states[idx] = HTBL_OCCUPIED;
		memcpy(key_ptr(h, idx), key, h->key_size);
		h->occupancy++;
	}
	memcpy(value_ptr(h, idx), value, h->value_size);
	return true;
}

bool htable_remove(struct htable *h, const void *key)
{
	size_t i;
	bool removed = htable_query(h, key, &i);
	if (removed) {
		h->states[i] = HTBL_DELETED;
		h->occupancy--;
	}
	return removed;
}
