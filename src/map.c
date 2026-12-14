#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "map.h"

#define MAP_INITIAL_BUCKETS 16

typedef struct entry {
    char *key;
    void *value;
    size_t hash;
    struct entry *next;
} entry;

struct map {
    entry **buckets;
    size_t bucket_count;
    size_t size;
    map_hash_fn hash;
};

size_t map_hash_fnv1a(const char *key)
{
    uint64_t hash = UINT64_C(0xcbf29ce484222325);

    for (const unsigned char *p = (const unsigned char *)key; *p != '\0'; p++) {
        hash ^= *p;
        hash *= UINT64_C(0x00000100000001b3);
    }
    return (size_t)hash;
}

map *map_create_with_hash(map_hash_fn hash)
{
    if (hash == NULL) {
        return NULL;
    }

    map *m = malloc(sizeof(*m));
    if (m == NULL) {
        return NULL;
    }

    m->buckets = calloc(MAP_INITIAL_BUCKETS, sizeof(entry *));
    if (m->buckets == NULL) {
        free(m);
        return NULL;
    }

    m->bucket_count = MAP_INITIAL_BUCKETS;
    m->size = 0;
    m->hash = hash;
    return m;
}

map *map_create(void)
{
    return map_create_with_hash(map_hash_fnv1a);
}

void map_free(map *m)
{
    if (m == NULL) {
        return;
    }

    for (size_t i = 0; i < m->bucket_count; i++) {
        entry *e = m->buckets[i];
        while (e != NULL) {
            entry *next = e->next;
            free(e->key);
            free(e);
            e = next;
        }
    }
    free(m->buckets);
    free(m);
}

size_t map_size(const map *m)
{
    return m->size;
}

size_t map_bucket_count(const map *m)
{
    return m->bucket_count;
}

static entry *map_find(const map *m, const char *key, size_t hash)
{
    for (entry *e = m->buckets[hash % m->bucket_count]; e != NULL; e = e->next) {
        if (e->hash == hash && strcmp(e->key, key) == 0) {
            return e;
        }
    }
    return NULL;
}

static void map_grow(map *m)
{
    if (m->bucket_count > SIZE_MAX / 2 / sizeof(entry *)) {
        return;
    }

    size_t new_count = m->bucket_count * 2;
    entry **new_buckets = calloc(new_count, sizeof(entry *));
    if (new_buckets == NULL) {
        return; /* keep working with longer chains */
    }

    for (size_t i = 0; i < m->bucket_count; i++) {
        entry *e = m->buckets[i];
        while (e != NULL) {
            entry *next = e->next;
            size_t index = e->hash % new_count;
            e->next = new_buckets[index];
            new_buckets[index] = e;
            e = next;
        }
    }

    free(m->buckets);
    m->buckets = new_buckets;
    m->bucket_count = new_count;
}

bool map_put(map *m, const char *key, void *value)
{
    if (key == NULL) {
        return false;
    }

    size_t hash = m->hash(key);
    entry *e = map_find(m, key, hash);
    if (e != NULL) {
        e->value = value;
        return true;
    }

    if ((m->size + 1) * 4 > m->bucket_count * 3) {
        map_grow(m);
    }

    e = malloc(sizeof(*e));
    if (e == NULL) {
        return false;
    }

    size_t len = strlen(key) + 1;
    e->key = malloc(len);
    if (e->key == NULL) {
        free(e);
        return false;
    }

    memcpy(e->key, key, len);
    e->value = value;
    e->hash = hash;

    size_t index = hash % m->bucket_count;
    e->next = m->buckets[index];
    m->buckets[index] = e;
    m->size++;
    return true;
}

void *map_get(const map *m, const char *key)
{
    if (key == NULL) {
        return NULL;
    }

    entry *e = map_find(m, key, m->hash(key));
    return e == NULL ? NULL : e->value;
}

bool map_contains(const map *m, const char *key)
{
    return key != NULL && map_find(m, key, m->hash(key)) != NULL;
}

bool map_remove(map *m, const char *key)
{
    if (key == NULL) {
        return false;
    }

    size_t hash = m->hash(key);
    entry **link = &m->buckets[hash % m->bucket_count];

    while (*link != NULL) {
        entry *e = *link;
        if (e->hash == hash && strcmp(e->key, key) == 0) {
            *link = e->next;
            free(e->key);
            free(e);
            m->size--;
            return true;
        }
        link = &e->next;
    }
    return false;
}
