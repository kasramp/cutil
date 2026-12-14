#ifndef MAP_H
#define MAP_H

#include <stdbool.h>
#include <stddef.h>

typedef struct map map;

/* Hash function used to place keys into buckets. */
typedef size_t (*map_hash_fn)(const char *key);

/* Default hash function, 64-bit FNV-1a. */
size_t map_hash_fnv1a(const char *key);

map *map_create(void);
map *map_create_with_hash(map_hash_fn hash);
void map_free(map *m);

size_t map_size(const map *m);
size_t map_bucket_count(const map *m);
bool map_put(map *m, const char *key, void *value);
void *map_get(const map *m, const char *key);
bool map_contains(const map *m, const char *key);
bool map_remove(map *m, const char *key);

#endif
