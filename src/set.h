#ifndef SET_H
#define SET_H

#include <stdbool.h>
#include <stddef.h>

#include "map.h"

typedef struct set set;

set *set_create(void);
set *set_create_with_hash(map_hash_fn hash);
void set_free(set *s);

size_t set_size(const set *s);
bool set_add(set *s, const char *element);
bool set_contains(const set *s, const char *element);
bool set_remove(set *s, const char *element);

#endif
