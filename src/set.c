#include <stdlib.h>

#include "set.h"

struct set {
    map *items;
};

set *set_create_with_hash(map_hash_fn hash)
{
    set *s = malloc(sizeof(*s));
    if (s == NULL) {
        return NULL;
    }

    s->items = map_create_with_hash(hash);
    if (s->items == NULL) {
        free(s);
        return NULL;
    }
    return s;
}

set *set_create(void)
{
    return set_create_with_hash(map_hash_fnv1a);
}

void set_free(set *s)
{
    if (s == NULL) {
        return;
    }
    map_free(s->items);
    free(s);
}

size_t set_size(const set *s)
{
    return map_size(s->items);
}

bool set_add(set *s, const char *element)
{
    if (map_contains(s->items, element)) {
        return false;
    }
    return map_put(s->items, element, NULL);
}

bool set_contains(const set *s, const char *element)
{
    return map_contains(s->items, element);
}

bool set_remove(set *s, const char *element)
{
    return map_remove(s->items, element);
}
