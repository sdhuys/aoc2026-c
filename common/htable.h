#pragma once
#include <stdbool.h>
#include <stddef.h>

typedef enum { HTBL_EMPTY, HTBL_DELETED, HTBL_OCCUPIED } table_entry_state;

struct htable {
	size_t capacity;
	size_t occupancy;

	void *keys;
	void *values;
	table_entry_state *states;

	size_t key_size;
	size_t value_size;

	size_t (*hash)(const void *key);
	bool (*is_equal)(const void *a, const void *b);
};

struct htable *htable_create(size_t capacity,
			     size_t key_size,
			     size_t value_size,
			     size_t (*hash)(const void *key),
			     bool (*is_equal)(const void *a, const void *b));
void htable_destroy(struct htable *htable);
bool htable_insert(struct htable *h, const void *key, const void *value);
bool htable_remove(struct htable *h, const void *key);
void *htable_get(struct htable *h, const void(*key));
